// GForceCam: efeito de forca G na camera (primeira pessoa) ao dirigir. AML 64 bits.
#include <mod/amlmod.h>
#include <mod/logger.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <fstream>
#include <map>
#include <sys/stat.h>

MYMOD(net.gforcecam, GForceCam, 1.0, Claude)

struct V3 { float x, y, z; };

// offsets 64 bits (DWARF do libGTASA 2.10)
static const int OFF_CAM_RWCAMERA = 0x930;
static const int OFF_CAM_MATRIX   = 0x970; // CMatrix, pos em +0x30
static const int OFF_PLC_MATRIX   = 24;    // CPlaceable::m_matrix (ponteiro)
static const int OFF_PHY_MOVESPD  = 0x68;  // CPhysical::m_vecMoveSpeed

static void* g_cam = nullptr;
static void* (*FindPlayerVehicle)(int, bool) = nullptr;
static float* g_timeStep = nullptr;
static uint8_t* g_userPause = nullptr;
static uint8_t* g_codePause = nullptr;
static void (*RwFrameRotate)(void*, const V3*, float, int) = nullptr;
static void (*RwFrameTranslate)(void*, const V3*, int) = nullptr;
static void (*RwFrameUpdateObjects)(void*) = nullptr;

// ---- config ----
static float cfgPitch = 0.35f;      // graus por m/s2 (acelerar/frear)
static float cfgRoll = 0.45f;       // graus por m/s2 (curva)
static float cfgShiftLon = 0.012f;  // metros por m/s2 (frente/tras)
static float cfgShiftLat = 0.012f;  // metros por m/s2 (lado)
static float cfgMaxPitch = 4.0f;    // graus
static float cfgMaxRoll = 5.0f;     // graus
static float cfgMaxShift = 0.12f;   // metros
static float cfgSmooth = 6.0f;      // resposta (maior = mais rapido)
static float cfgAccelFilter = 8.0f; // filtro da aceleracao
static float cfgPitchSign = 1.0f;
static float cfgRollSign = 1.0f;
static float cfgOnlyNearDist = 3.0f; // so aplica se a camera estiver a menos disso do centro do carro (1a pessoa)
static int cfgEnabled = 1;

static std::string IniPath()
{
    std::string dir = std::string(aml->GetConfigPath()) + "/gForceCam";
    mkdir(dir.c_str(), 0777);
    return dir + "/gForceCam.ini";
}

static void WriteDefaults(const std::string& p)
{
    FILE* f = fopen(p.c_str(), "w");
    if (!f) return;
    fprintf(f,
        "; GForceCam - efeito de forca G na camera\n"
        "; Enabled: 1 liga, 0 desliga\n"
        "Enabled=%d\n"
        "; graus por m/s2 de aceleracao (frente/tras) e de curva\n"
        "PitchPerAccel=%g\nRollPerAccel=%g\n"
        "; metros por m/s2 de deslocamento da cabeca\n"
        "ShiftLonPerAccel=%g\nShiftLatPerAccel=%g\n"
        "; limites\n"
        "MaxPitch=%g\nMaxRoll=%g\nMaxShift=%g\n"
        "; Smooth: velocidade de resposta. AccelFilter: filtro da aceleracao (maior = mais reativo)\n"
        "Smooth=%g\nAccelFilter=%g\n"
        "; use -1 para inverter o sentido do efeito\n"
        "PitchSign=%g\nRollSign=%g\n"
        "; so aplica quando a camera esta a menos de X metros do centro do veiculo (primeira pessoa)\n"
        "OnlyNearDist=%g\n",
        cfgEnabled, cfgPitch, cfgRoll, cfgShiftLon, cfgShiftLat, cfgMaxPitch, cfgMaxRoll, cfgMaxShift,
        cfgSmooth, cfgAccelFilter, cfgPitchSign, cfgRollSign, cfgOnlyNearDist);
    fclose(f);
}

static void LoadCfg()
{
    std::string p = IniPath();
    std::ifstream in(p);
    if (!in.good()) { WriteDefaults(p); return; }
    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty() || line[0] == ';' || line[0] == '[') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = line.substr(0, eq), v = line.substr(eq + 1);
        float fv = (float)atof(v.c_str());
        if (k == "Enabled") cfgEnabled = (int)fv;
        else if (k == "PitchPerAccel") cfgPitch = fv;
        else if (k == "RollPerAccel") cfgRoll = fv;
        else if (k == "ShiftLonPerAccel") cfgShiftLon = fv;
        else if (k == "ShiftLatPerAccel") cfgShiftLat = fv;
        else if (k == "MaxPitch") cfgMaxPitch = fv;
        else if (k == "MaxRoll") cfgMaxRoll = fv;
        else if (k == "MaxShift") cfgMaxShift = fv;
        else if (k == "Smooth") cfgSmooth = fv;
        else if (k == "AccelFilter") cfgAccelFilter = fv;
        else if (k == "PitchSign") cfgPitchSign = fv;
        else if (k == "RollSign") cfgRollSign = fv;
        else if (k == "OnlyNearDist") cfgOnlyNearDist = fv;
    }
}

// ---- estado ----
static V3 vPrev = {0, 0, 0};
static bool hasPrev = false;
static void* lastVeh = nullptr;
static V3 aSm = {0, 0, 0};      // aceleracao filtrada (mundo)
static float curPitch = 0, curRoll = 0;
static V3 curShift = {0, 0, 0};
static bool nearOk = false;

static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static float dot(const V3& a, const V3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static const float* VehMatrix(void* veh)
{
    return *(float**)((char*)veh + OFF_PLC_MATRIX);
}

DECL_HOOKv(CCamera_Process, void* self)
{
    CCamera_Process(self);
    if (!cfgEnabled) return;
    if ((g_userPause && *g_userPause) || (g_codePause && *g_codePause)) return;

    float step = g_timeStep ? *g_timeStep : 1.0f;
    float dt = step * 0.02f;
    if (dt <= 0.0001f || dt > 0.2f) return;

    void* veh = FindPlayerVehicle ? FindPlayerVehicle(-1, false) : nullptr;
    const float* m = veh ? VehMatrix(veh) : nullptr;

    float tgtPitch = 0, tgtRoll = 0;
    V3 tgtShift = {0, 0, 0};
    nearOk = false;

    if (veh && m)
    {
        const float* ms = (const float*)((char*)veh + OFF_PHY_MOVESPD);
        V3 v = { ms[0] * 50.0f, ms[1] * 50.0f, ms[2] * 50.0f };
        if (!hasPrev || veh != lastVeh) { vPrev = v; aSm = {0, 0, 0}; hasPrev = true; lastVeh = veh; }
        V3 a = { (v.x - vPrev.x) / dt, (v.y - vPrev.y) / dt, (v.z - vPrev.z) / dt };
        vPrev = v;
        // ignora picos (colisoes/teleportes)
        a.x = clampf(a.x, -30.f, 30.f); a.y = clampf(a.y, -30.f, 30.f); a.z = 0;
        float k = clampf(dt * cfgAccelFilter, 0.f, 1.f);
        aSm.x += (a.x - aSm.x) * k; aSm.y += (a.y - aSm.y) * k;

        V3 right = { m[0], m[1], m[2] };
        V3 fwd = { m[4], m[5], m[6] };
        float aF = dot(aSm, fwd);
        float aR = dot(aSm, right);

        // acelerou: cabeca vai para tras (camera inclina para cima); frenou: para frente
        tgtPitch = clampf(cfgPitchSign * cfgPitch * aF, -cfgMaxPitch, cfgMaxPitch);
        // curva para a direita (aR>0): corpo vai para a esquerda/fora
        tgtRoll = clampf(cfgRollSign * cfgRoll * aR, -cfgMaxRoll, cfgMaxRoll);
        float sl = clampf(-cfgShiftLon * aF, -cfgMaxShift, cfgMaxShift);
        float sr = clampf(-cfgShiftLat * aR, -cfgMaxShift, cfgMaxShift);
        tgtShift = { fwd.x * sl + right.x * sr, fwd.y * sl + right.y * sr, 0 };

        // camera perto do carro?
        const float* cm = (const float*)((char*)g_cam + OFF_CAM_MATRIX);
        const float* vp = m + 12; // pos em +0x30 (12 floats)
        float dx = cm[12] - vp[0], dy = cm[13] - vp[1], dz = cm[14] - vp[2];
        nearOk = (dx * dx + dy * dy + dz * dz) < cfgOnlyNearDist * cfgOnlyNearDist;
    }
    else { hasPrev = false; lastVeh = nullptr; aSm = {0, 0, 0}; }

    float k2 = clampf(dt * cfgSmooth, 0.f, 1.f);
    curPitch += (tgtPitch - curPitch) * k2;
    curRoll += (tgtRoll - curRoll) * k2;
    curShift.x += (tgtShift.x - curShift.x) * k2;
    curShift.y += (tgtShift.y - curShift.y) * k2;
}

DECL_HOOKv(CCamera_CopyCameraMatrixToRWCam, void* self, bool b)
{
    CCamera_CopyCameraMatrixToRWCam(self, b);
    if (!cfgEnabled || !nearOk || !RwFrameRotate) return;
    if (fabsf(curPitch) < 0.001f && fabsf(curRoll) < 0.001f && fabsf(curShift.x) < 0.0005f && fabsf(curShift.y) < 0.0005f) return;

    void* rwCam = *(void**)((char*)g_cam + OFF_CAM_RWCAMERA);
    if (!rwCam) return;
    void* frame = *(void**)((char*)rwCam + 8); // RwObject.parent
    if (!frame) return;

    // 0 replace, 1 preconcat (local), 2 postconcat (mundo)
    V3 shift = { curShift.x, curShift.y, 0 };
    RwFrameTranslate(frame, &shift, 2);
    V3 axZ = {0, 0, 1}, axX = {1, 0, 0};
    RwFrameRotate(frame, &axZ, curRoll, 1);
    RwFrameRotate(frame, &axX, curPitch, 1);
    RwFrameUpdateObjects(frame);
}

extern "C" void OnModLoad()
{
    LoadCfg();
    void* h = aml->GetLibHandle("libGTASA.so");
    SET_TO(g_cam, aml->GetSym(h, "TheCamera"));
    SET_TO(FindPlayerVehicle, aml->GetSym(h, "_Z17FindPlayerVehicleib"));
    SET_TO(g_timeStep, aml->GetSym(h, "_ZN6CTimer12ms_fTimeStepE"));
    SET_TO(g_userPause, aml->GetSym(h, "_ZN6CTimer11m_UserPauseE"));
    SET_TO(g_codePause, aml->GetSym(h, "_ZN6CTimer11m_CodePauseE"));
    SET_TO(RwFrameRotate, aml->GetSym(h, "_Z13RwFrameRotateP7RwFramePK5RwV3df15RwOpCombineType"));
    SET_TO(RwFrameTranslate, aml->GetSym(h, "_Z16RwFrameTranslateP7RwFramePK5RwV3d15RwOpCombineType"));
    SET_TO(RwFrameUpdateObjects, aml->GetSym(h, "_Z20RwFrameUpdateObjectsP7RwFrame"));
    if (!g_cam || !FindPlayerVehicle || !RwFrameRotate || !RwFrameTranslate || !RwFrameUpdateObjects) return;
    HOOK(CCamera_Process, aml->GetSym(h, "_ZN7CCamera7ProcessEv"));
    HOOK(CCamera_CopyCameraMatrixToRWCam, aml->GetSym(h, "_ZN7CCamera23CopyCameraMatrixToRWCamEb"));
}
