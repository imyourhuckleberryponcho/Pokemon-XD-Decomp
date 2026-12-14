#include <dolphin/types.h>
#include <game/gcdata.h>
#include <game/gcptr.h>

struct GSvec {
    f32 x, y, z;
};

typedef f32 GSmtx[3][4];

struct ColTri {
    gc_vec(GSvec) v[3];
    gc_vec(GSvec) normal;
};

struct ColMesh {
    gc_ptr32(ColTri) tris;
    gc_be32 numTris;
};

struct ColObj {
    u8 unk0[0x38];
    gc_ptr32(ColMesh) mesh;
    u8 unk3C[4];
};

struct CCDFileHead {
    gc_ptr32(ColObj) objs;
    gc_be32 numObjs;
};
#ifndef __MWERKS__
static_assert(sizeof(ColTri) == 0x30, "ColTri stride in the CCD file");
static_assert(sizeof(ColObj) == 0x40, "ColObj stride in the CCD file");
#endif

extern "C" {
f32 PSVECSquareDistance(const GSvec* a, const GSvec* b);
f32 PSVECDistance(const GSvec* a, const GSvec* b);
void PSVECSubtract(const GSvec* a, const GSvec* b, GSvec* dst);
void PSMTXMultVec(const GSmtx m, const GSvec* src, GSvec* dst);
void* memset(void* dst, int c, unsigned long n);
CCDFileHead* GScolsys2GetCCDFileHead(void);
void GScolsys2GetObjEnable(u32 index, bool* enable);
void GScolsys2GetObjMatrix(GSmtx m, u32 index);
void GScolsys2GetObjRotMatrix(GSmtx m, u32 index);
bool GScolsys2UtilGetCpPlaneLine(GSvec* cp, f32* t, GSvec* normal, GSvec* tri, GSvec* start, GSvec* end);
bool GScolsy2UtilChkInTri(GSvec* p, GSvec* tri, GSvec* normal);
}

static int getCpSegPolyArray(bool* hits, GSvec* start, GSvec* ends, u32 num, GSvec* tri, GSvec* normal) {
    u32 i;
    bool hit = false;
    bool valid = true;
    GSvec cp;
    f32 t;
    GSvec* end = ends;

    for (i = 0; i < num; i++, end++, hits++) {
        if (*hits) {
            continue;
        }
        if (PSVECSquareDistance(start, end) < 0.00001f) {
            valid = false;
        } else if (!GScolsys2UtilGetCpPlaneLine(&cp, &t, normal, tri, start, end)) {
            valid = false;
        } else if (t < 0.0f || t > 1.0f) {
            valid = false;
        } else if (!GScolsy2UtilChkInTri(&cp, tri, normal)) {
            valid = false;
        } else {
            hit = true;
            *hits = true;
        }
    }
    if (valid) {
        return -1;
    }
    return hit != false;
}

static inline bool checkSegTri(GSvec* start, GSvec* end, GSvec* tri, GSvec* normal) {
    GSvec cp;
    f32 t;
    if (!GScolsys2UtilGetCpPlaneLine(&cp, &t, normal, tri, start, end)) {
        return false;
    }
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    if (!GScolsy2UtilChkInTri(&cp, tri, normal)) {
        return false;
    }
    return true;
}

extern "C" {

static inline int getMdlSunArray(bool* hits, GSvec* start, GSvec* ends, u32 num, ColMesh* mesh, GSmtx mtx, GSmtx rot) {
    GSvec verts[3];
    GSvec normal;
    ColTri* tri;
    u32 j;
    s32 k;
    int result;

    result = 0;
    tri = mesh->tris;
    for (j = 0; j < mesh->numTris; j++, tri++) {
        PSMTXMultVec(rot, GC_VEC3P(GSvec, &tri->normal), &normal);
        for (k = 0; k < 3; k++) {
            PSMTXMultVec(mtx, GC_VEC3P(GSvec, &tri->v[k]), &verts[k]);
        }
        int res = getCpSegPolyArray(hits, start, ends, num, verts, &normal);
        if (res < 0) {
            result = -1;
            break;
        } else if (res > 0) {
            result = 1;
        }
    }
    return result;
}

static inline bool getSunArrayList(bool* hits, GSvec* start, GSvec* ends, u32 num) {
    ColObj* obj;
    ColMesh* mesh;
    u32 i;
    bool found;
    CCDFileHead* head;
    GSmtx mtx;
    GSmtx rot;
    bool enable;

    found = false;
    head = GScolsys2GetCCDFileHead();
    obj = head->objs;
    for (i = 0; i < head->numObjs; i++, obj++) {
        GScolsys2GetObjEnable(i, &enable);
        if (!enable) {
            continue;
        }
        mesh = obj->mesh;
        if (mesh == NULL) {
            continue;
        }
        GScolsys2GetObjMatrix(mtx, i);
        GScolsys2GetObjRotMatrix(rot, i);
        int result = getMdlSunArray(hits, start, ends, num, mesh, mtx, rot);
        if (result < 0) {
            found = true;
            break;
        } else if (result > 0) {
            found = true;
        }
    }
    return found;
}

bool GScolsys2SunArray(bool* hits, GSvec* start, GSvec* ends, u32 num) {
    if (GScolsys2GetCCDFileHead() == NULL) {
        return false;
    }
    memset(hits, 0, num);
    return getSunArrayList(hits, start, ends, num);
}

static inline bool getMdlSun(GSvec* start, GSvec* end, GSvec* dir, ColMesh* mesh, GSmtx mtx, GSmtx rot) {
    GSvec verts[3];
    GSvec normal;
    ColTri* tri;
    u32 j;
    s32 k;

    tri = mesh->tris;
    for (j = 0; j < mesh->numTris; j++, tri++) {
        PSMTXMultVec(rot, GC_VEC3P(GSvec, &tri->normal), &normal);
        for (k = 0; k < 3; k++) {
            PSMTXMultVec(mtx, GC_VEC3P(GSvec, &tri->v[k]), &verts[k]);
        }
        if (checkSegTri(start, end, verts, &normal)) {
            return true;
        }
    }
    return false;
}

static inline bool getSunList(GSvec* start, GSvec* end) {
    ColObj* obj;
    ColMesh* mesh;
    u32 i;
    CCDFileHead* head;
    GSmtx mtx;
    GSmtx rot;
    GSvec dir;
    bool enable;

    head = GScolsys2GetCCDFileHead();
    PSVECSubtract(end, start, &dir);
    obj = head->objs;
    for (i = 0; i < head->numObjs; i++, obj++) {
        GScolsys2GetObjEnable(i, &enable);
        if (!enable) {
            continue;
        }
        mesh = obj->mesh;
        if (mesh == NULL) {
            continue;
        }
        GScolsys2GetObjMatrix(mtx, i);
        GScolsys2GetObjRotMatrix(rot, i);
        if (getMdlSun(start, end, &dir, mesh, mtx, rot)) {
            return true;
        }
    }
    return false;
}

bool GScolsys2Sun(GSvec* start, GSvec* end) {
    if (GScolsys2GetCCDFileHead() == NULL) {
        return false;
    }
    if (PSVECDistance(end, start) <= 0.0f) {
        return false;
    }
    return getSunList(start, end);
}

}
