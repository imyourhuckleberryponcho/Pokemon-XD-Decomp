#ifndef __MWERKS__
#include <game/psq.h>
#endif
#include <dolphin/types.h>
#include <game/gcptr.h>
#include <game/gcdata.h>
#include <game/hsdarchive.h>
#include <game/wazaentry.h>

#pragma pool_strings off

struct GSvec {
    f32 x, y, z;
};

struct _GScamera;
struct _GSmodel;
class WazaSequence;

enum GSmodelAnimType {
    GS_ANIM_TYPE_0,
    GS_ANIM_TYPE_1
};

static inline f32 __OSu16tof32(register const u16* arg) {
    register f32 ret;
#ifdef __MWERKS__
    asm { psq_l ret, 0(arg), 1, 3 }
#else
    ret = PSQ_LOAD(arg, 0, 3);
#endif
    return ret;
}

enum GSgfxLayerID {};
enum GSgfxLayerType {};
#include <game/gsgfxlayer.h>

struct GSgfxLayer : public GSgfxLayerData {
public:
    void SetDistortionParams(float (*mtx)[3], s8 flag);

};

class NullSequence {
public:
    virtual ~NullSequence();
    virtual void Update(f32 dt);
    virtual void GetPosition(GSvec* pos);
    virtual void GetRotation(GSvec* rot);
    virtual void GetScale(GSvec* scale);
    virtual void SetPosition(GSvec* pos);
    virtual void SetRotation(GSvec* rot);
    virtual void SetScale(GSvec* scale);
    virtual void SetVisibility(bool visible);

    void Remove(WazaSequence* sequence);
    void Add(WazaSequence* sequence);

    u16 m_unk4;
    bool m_visible;
    u8 m_unk7;
    s32 m_kind;
};

class ModelSequence : public NullSequence {
public:
    void LinkWithWazaSequence(WazaSequence* seq);
    bool ModelMotionStart();
    void DoDefaultAnimation(GSmodelAnimType type, bool restart);
    void DestroyParticles(bool children, bool restart);

    u8 unkC[0x30 - 0xC];
    void* m_list;
    void* m_camera;
    void* m_next;
    u8 unk3C[0x51 - 0x3C];
    u8 m_maxSection;
    u8 m_section;
    u8 unk53;
    u8 m_flags;
    u8 unk55;
    u8 m_busy;
    u8 unk57[0x64 - 0x57];
    void* m_unk64;
    u8 unk68[0x78 - 0x68];
    void* unk78[7];
    _GSmodel* m_model;
    void* m_particle;
};

class SequenceEntry {
public:
    SequenceEntry();
    virtual ~SequenceEntry();
    virtual bool Start();
    virtual bool Update(f32 dt);
    virtual void End();
    virtual void Stop(bool immediate);
    virtual void SetRenderCamera(_GScamera* camera);
    void Link();

    SEQUENCE_ENTRY_MEMBERS
};

class MainSequenceEntry {
public:
    MainSequenceEntry(WazaSequence* seq, u8** data);
#ifdef __MWERKS__
    ~MainSequenceEntry();
#else
    virtual ~MainSequenceEntry();
#endif
#ifdef __MWERKS__
    u8 unk[0x34];
#else
    alignas(8) u8 unk[sizeof(SequenceEntry) + 4];
#endif
};

class CameraEntry : public SequenceEntry {
public:
    CameraEntry(WazaSequence* seq, u8** data);
    static bool Load(u8** data);
    static void Unload(u8** data);
    CAMERA_ENTRY_MEMBERS
};

class ModelEntry : public SequenceEntry {
public:
    ModelEntry(WazaSequence* seq, u8** data);
    static bool Load(u8** data);
    static void Unload(u8** data);
    MODEL_ENTRY_MEMBERS
};

class ParticleEntry : public SequenceEntry {
public:
    ParticleEntry(WazaSequence* seq, u8** data);
    static bool Load(u8** data);
    static void Unload(u8** data);
    PARTICLE_ENTRY_MEMBERS
};

class EffectEntry : public SequenceEntry {
public:
    EffectEntry(WazaSequence* seq, u8** data);
    static bool Load(u8** data);
    static void Unload(u8** data);
    EFFECT_ENTRY_MEMBERS(EffectKey* m_keys)
};

class SoundEntry : public SequenceEntry {
public:
    SoundEntry(WazaSequence* seq, u8** data);
    static bool Load(u8** data);
    static void Unload(u8** data);
    SOUND_ENTRY_MEMBERS
};

class EventEntry : public SequenceEntry {
public:
    EventEntry(WazaSequence* seq, u8** data);
    static bool Load(u8** data);
    static void Unload(u8** data);
    EVENT_ENTRY_MEMBERS
};

class LensFlareEntry : public SequenceEntry {
public:
    LensFlareEntry(WazaSequence* seq, u8** data);
    static bool Load(u8** data);
    static void Unload(u8** data);
    LENSFLARE_ENTRY_MEMBERS
};

struct WazaHeader {
    gc_be16 distortion;
    gc_be16 section;
    gc_bes32 count;
    gc_be32 flags;
    gc_be32 partKind;
    gc_bes32 version;
    gc_bes32 cameraSize;
    gc_be32 unk18;
    gc_ptr32(HSD_Archive) camera;
};

struct WazaResourceEntry {
    u32 groupID;
    u32 unk4;
};

struct WazaWzxEntry {
    u16 res[3];
};

struct WazaExtWzxEntry {
    u8 variation;
    u8 pad1;
    u16 wazaID;
    u16 res[3];
};

f32 wazaSequenceSysGetWazaTime(ModelSequence* seq, WazaSequence* waza, u8 mode);
f32 wazaSequenceSysNullGetWazaTime(WazaSequence* waza, u8 mode);

class WazaSequence {
public:
    WazaSequence(NullSequence* owner, u16 wazaID, u8 kind, u8 variation);
    ~WazaSequence();
    bool LoadData(u8* data);
    bool IsImpactPoint(u8 flag);
    SequenceEntry* GetEntryFromID(u8 id);
    bool Update(f32 dt);
    void ApplyStop();
    inline void ApplyStopInline();
    void Start(bool camera);
    void SetRenderCamera(_GScamera* camera);
    static int GetNumVariations(u16 wazaID, u16 kind);
    static void Unload(u8* data);
    static bool Load(u8* data, u32 a, u32 b);

    bool IsActive() const {
        return m_active && !m_finished;
    }

    inline f32 GetTime(u8 mode) {
        if (m_owner->m_kind == 1) {
            return wazaSequenceSysGetWazaTime((ModelSequence*)m_owner, this, mode);
        }
        return wazaSequenceSysNullGetWazaTime(this, mode);
    }

    WAZA_SEQUENCE_MEMBERS(NullSequence)
};

void* operator new(size_t size);
void operator delete(void* p);

extern WazaSequence* g_LastStartedWaza;
extern u8 g_EnableModelLayerChange;
extern "C" WazaResourceEntry waza_resource_data[];
extern "C" WazaWzxEntry waza_wzx_data[];
extern "C" WazaExtWzxEntry waza_ext_wzx_data[];
extern "C" u16 waza_generic_wzx_data[];
extern "C" u32 waza_wzx_data_number;
extern "C" u32 waza_ext_wzx_data_number;
extern "C" u32 waza_generic_wzx_data_number;

extern "C" {
void GSmodelLinkToGSparticleBank(_GSmodel* model, void* bank);
void GSmodelSetRenderLayer(_GSmodel* model, s32 count, s32* layers);
void GSresFreeResource(u32 grp, u32 id);
void GSresIsUniqueID(u32 grp, u32 id, u8 unique);
void* GSresGetResource(u32 grp, u32 id);
GSgfxLayer* GSgfxLayerGetLayerList();
s32 HSD_ArchiveParse(HSD_Archive* archive, u8* src, u32 size);
void loadCamera(HSD_Archive* archive, u32 arg1, u32 arg2);
s32 wazaSequenceSysGetResID(void);
bool wazaSequenceSysIsValidWaza(WazaSequence* waza);
void battleCameraStartWaza(WazaSequence* waza);
void battleGridHideModelsExcept(NullSequence* seq);
}

f32 wazaSequenceSysGetWazaTime(ModelSequence* seq, WazaSequence* waza, u8 mode);
f32 wazaSequenceSysNullGetWazaTime(WazaSequence* waza, u8 mode);
void wazaSequenceSysFreeWazaResource(WazaSequence* waza);
void wazaSequenceSysApplyStop();
void wazaSequenceSysResetAnimationExcept(ModelSequence* except);
u8* wazaSequenceSysLoadResource(u32 a, u32 b);
u16 wazaSequenceSysGetResourceID(ModelSequence* seq, u16 wazaID, u16 kind, u8 variation);

static f32 distmtx[2][3] = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}};

static inline ModelSequence* AsModel(NullSequence* seq) {
    ModelSequence* r;
    if (seq->m_kind == 1) {
        r = (ModelSequence*)seq;
    } else {
        r = 0;
    }
    return r;
}

static inline u8* Align32(u8* p) {
    return (u8*)(((GCuptr)p + 0x1F) & ~(GCuptr)0x1F);
}

bool WazaSequence::Load(u8* data, u32 a, u32 b) {
    u8* p = data;
    MainSequenceEntry main(0, &p);
    WazaHeader* hdr;
    u16 count;
    u16 i;

    wazaSequenceSysGetResID();
    hdr = (WazaHeader*)p;
    p = (u8*)hdr + 0x20;
    count = hdr->count - 1;
    p = Align32(p);
    hdr->camera = 0;
    if (hdr->cameraSize != 0) {
        HSD_Archive* archive = (HSD_Archive*)operator new(HSD_ARCHIVE_SIZE);
        if (archive != 0) {
            hdr->camera = archive;
            HSD_ArchiveParse(archive, p, hdr->cameraSize);
        }
        p = p + (((u32)hdr->cameraSize + 0x1F) & ~0x1F);
    }
    if (count != 0) {
        for (i = 0; i < count; i++) {
            switch (GC_AT(u32, p, 4)) {
            case 1:
                if (!CameraEntry::Load(&p)) {
                    return false;
                }
                break;
            case 2:
                if (!ModelEntry::Load(&p)) {
                    return false;
                }
                break;
            case 3:
                if (!ParticleEntry::Load(&p)) {
                    return false;
                }
                break;
            case 4:
                if (!EffectEntry::Load(&p)) {
                    return false;
                }
                break;
            case 5:
                if (!SoundEntry::Load(&p)) {
                    return false;
                }
                break;
            case 6:
                if (!EventEntry::Load(&p)) {
                    return false;
                }
                break;
            case 7:
                if (!LensFlareEntry::Load(&p)) {
                    return false;
                }
                break;
            default:
                return false;
            }
        }
    }
    return true;
}

void WazaSequence::Unload(u8* data) {
    u8* p = data;
    MainSequenceEntry main(0, &p);
    WazaHeader* hdr = (WazaHeader*)p;
    u16 count;
    u16 i;

    p = (u8*)hdr + 0x20;
    count = hdr->count - 1;
    p = Align32(p);
    if (hdr->camera != 0) {
        operator delete(hdr->camera);
        hdr->camera = 0;
    }
    if (hdr->cameraSize != 0) {
        p = p + (((u32)hdr->cameraSize + 0x1F) & ~0x1F);
    }
    if (count != 0) {
        for (i = 0; i < count; i++) {
            switch (GC_AT(u32, p, 4)) {
            case 1:
                CameraEntry::Unload(&p);
                break;
            case 2:
                ModelEntry::Unload(&p);
                break;
            case 3:
                ParticleEntry::Unload(&p);
                break;
            case 4:
                EffectEntry::Unload(&p);
                break;
            case 5:
                SoundEntry::Unload(&p);
                break;
            case 6:
                EventEntry::Unload(&p);
                break;
            case 7:
                LensFlareEntry::Unload(&p);
                break;
            default:
                break;
            }
        }
    }
}

WazaSequence::WazaSequence(NullSequence* owner, u16 wazaID, u8 kind, u8 variation) {
    m_time = 0.0f;
    m_duration = 0.0f;
    m_flags = 0;
    m_wazaID = 0;
    m_kind = 0;
    m_error = 0;
    m_resID = 0;
    m_numEntries = 0;
    m_section = 0;
    m_active = 0;
    m_started = 0;
    m_partKind = 0;
    m_finished = 0;
    m_camera = 0;
    m_entries = 0;
    m_owner = 0;
    m_next = 0;
    m_prev = 0;

    if (owner == 0) {
        m_error = 1;
        return;
    }
    if (kind == 0) {
        m_error = 1;
        return;
    }
    ModelSequence* ms = owner->m_kind == 1 ? (ModelSequence*)owner : 0;
    u16 resID = wazaSequenceSysGetResourceID(ms, wazaID, kind, variation);
    if (resID == 0) {
        m_error = 1;
        return;
    }
    u32 a = waza_resource_data[resID].groupID;
    u32 b = waza_resource_data[resID].unk4;
    if (a == 0 || b == 0) {
        m_error = 1;
        return;
    }
    u8* data = wazaSequenceSysLoadResource(a, b);
    m_resID = a;
    if (data == 0) {
        m_error = 1;
        return;
    }
    m_wazaID = wazaID;
    m_kind = kind;
    owner->Add(this);
    if (!LoadData(data)) {
        m_error = 2;
    }
}

WazaSequence::~WazaSequence() {
    if (m_active) {
        ApplyStopInline();
    }
    if (m_entries != 0) {
        delete m_entries;
    }
    if (m_camera != 0) {
        GSresFreeResource(20000, m_camera);
    }
    wazaSequenceSysFreeWazaResource(this);
    if (m_owner != 0) {
        m_owner->Remove(this);
    }
}

int WazaSequence::GetNumVariations(u16 wazaID, u16 kind) {
    int n = 0;
    if (kind == 0) {
        return 0;
    }
    if (kind == 4) {
        if (wazaID == 0 || wazaID >= waza_generic_wzx_data_number) {
            return 0;
        }
        if (waza_generic_wzx_data[wazaID] != 0) {
            n = 1;
        }
    } else {
        u16 idx = kind - 1;
        WazaExtWzxEntry* x = waza_ext_wzx_data;
        u32 i;
        if (wazaID == 0 || wazaID >= waza_wzx_data_number) {
            return 0;
        }
        if (waza_wzx_data[wazaID].res[idx] != 0) {
            n = 1;
        }
        for (i = 0; i < waza_ext_wzx_data_number; i++, x++) {
            if (x->wazaID == wazaID && x->res[idx] != 0) {
                n++;
            }
        }
    }
    return n;
}

static inline bool entryIsRunning(SequenceEntry* e) {
    bool running = false;
    if (e->m_state == 1 || e->m_state == 3) {
        running = true;
    }
    return running;
}

void WazaSequence::SetRenderCamera(_GScamera* camera) {
    SequenceEntry* e;
    for (e = m_entries; e != 0; e = e->m_next) {
        if (entryIsRunning(e)) {
            e->SetRenderCamera(camera);
        }
    }
}

void WazaSequence::Start(bool camera) {
    ModelSequence* ms;
    SequenceEntry* e;
    _GSmodel* model;
    GSgfxLayer* layer;

    if (m_active) {
        ApplyStopInline();
    }
    wazaSequenceSysApplyStop();
    e = m_entries;
    ms = AsModel(m_owner);
    if (ms != 0) {
        model = ms->m_model;
        ms->LinkWithWazaSequence(this);
        if (ms->m_busy != 0 && m_kind == 2) {
            wazaSequenceSysResetAnimationExcept(ms);
        }
        if (m_flags & 0x80000000) {
            ms->DestroyParticles(!(m_flags & 0x8000), false);
        }
        if (m_flags & 0x08000000) {
            GSmodelLinkToGSparticleBank(model, 0);
        }
        ms->ModelMotionStart();
        if ((m_flags & 2) && g_EnableModelLayerChange) {
            s32 layers[1] = {4};
            GSmodelSetRenderLayer(model, 1, layers);
        }
        if (camera) {
            battleCameraStartWaza(this);
        }
        if (m_flags & 0x04000000) {
            battleGridHideModelsExcept(ms);
        }
    }
    m_active = 1;
    for (; e != 0; e = e->m_next) {
        e->m_state = 0;
    }
    distmtx[0][1] = distmtx[1][1] = 0.5f * m_distortion;
    for (layer = GSgfxLayerGetLayerList(); layer != 0; layer = (*(GSgfxLayer**)&layer->next)) {
        if ((*(s32*)&layer->type) == 1) {
            layer->SetDistortionParams(distmtx, 0);
        }
    }
    m_time = 0.0f;
    m_started = 0;
    g_LastStartedWaza = Update(0.0f) ? this : 0;
}

static inline void resetWazaModelLayer(_GSmodel* model) {
    s32 layers[1] = {2};
    GSmodelSetRenderLayer(model, 1, layers);
}

inline void WazaSequence::ApplyStopInline() {
    ModelSequence* ms;
    SequenceEntry* e;
    GSgfxLayer* layer;

    m_finished = 0;
    if (m_active) {
        if (g_LastStartedWaza == this) {
            g_LastStartedWaza = 0;
        }
        ms = AsModel(m_owner);
        if (ms != 0) {
            _GSmodel* model = ms->m_model;
            if (m_flags & 0x08000000) {
                GSmodelLinkToGSparticleBank(model, ms->m_particle);
            }
            if (ms->m_busy == 0) {
                ms->DoDefaultAnimation(GS_ANIM_TYPE_1, false);
            }
            if ((m_flags & 2) && g_EnableModelLayerChange) {
                resetWazaModelLayer(model);
            }
        }
        for (e = m_entries; e != 0; e = e->m_next) {
            e->Stop(true);
        }
        distmtx[0][1] = distmtx[1][1] = 0.5f;
        for (layer = GSgfxLayerGetLayerList(); layer != 0; layer = (*(GSgfxLayer**)&layer->next)) {
            if ((*(s32*)&layer->type) == 1) {
                layer->SetDistortionParams(distmtx, 0);
            }
        }
        m_active = 0;
        m_started = 0;
    }
}

void WazaSequence::ApplyStop() {
    ModelSequence* ms;
    GSgfxLayer* layer;
    SequenceEntry* e;

    m_finished = 0;
    if (m_active) {
        if (g_LastStartedWaza == this) {
            g_LastStartedWaza = 0;
        }
        ms = AsModel(m_owner);
        if (ms != 0) {
            _GSmodel* model = ms->m_model;
            if (m_flags & 0x08000000) {
                GSmodelLinkToGSparticleBank(model, ms->m_particle);
            }
            if (ms->m_busy == 0) {
                ms->DoDefaultAnimation(GS_ANIM_TYPE_1, false);
            }
            if ((m_flags & 2) && g_EnableModelLayerChange) {
                resetWazaModelLayer(model);
            }
        }
        for (e = m_entries; e != 0; e = e->m_next) {
            e->Stop(true);
        }
        distmtx[0][1] = distmtx[1][1] = 0.5f;
        for (layer = GSgfxLayerGetLayerList(); layer != 0; layer = (*(GSgfxLayer**)&layer->next)) {
            if ((*(s32*)&layer->type) == 1) {
                layer->SetDistortionParams(distmtx, 0);
            }
        }
        m_active = 0;
        m_started = 0;
    }
}

bool WazaSequence::Update(f32 dt) {
    SequenceEntry* e = m_entries;
    int waiting = 0;
    int running = 0;
    ModelSequence* ms;

    m_time += dt;
    if (GetTime(3) > m_time) {
        running = 1;
    }
    ms = AsModel(m_owner);
    if (ms != 0) {
        u8 f = ms->m_flags;
        if ((f & 8) != 8 && (f & 0x10) == 0x10) {
            if (GetTime(2) < m_time) {
                return false;
            }
        }
        if (ms->m_section != 0 && (ms->m_flags & 4) != 4) {
            running++;
        }
    }
    for (; e != 0; e = e->m_next) {
        switch (e->m_state) {
        case 0:
            if (e->m_start <= 0.00001f + m_time) {
                if (e->Start()) {
                    running++;
                } else {
                    e->m_state = -1;
                }
            } else {
                e->m_nextTime = e->m_start;
                waiting++;
            }
            break;
        case 1:
            if (!e->Update(dt)) {
                e->Stop(false);
            } else {
                running++;
            }
            break;
        case 3:
            if (!e->Update(dt)) {
                e->Stop(false);
            }
            break;
        }
    }
    if (running + waiting == 0) {
        return false;
    }
    return m_started == 0;
}

SequenceEntry* WazaSequence::GetEntryFromID(u8 id) {
    SequenceEntry* e;
    for (e = m_entries; e != 0; e = e->m_next) {
        if (e->unk04 == id) {
            break;
        }
    }
    return e;
}

bool WazaSequence::IsImpactPoint(u8 flag) {
    if (flag == 4) {
        return m_active == 0;
    }
    return m_time >= GetTime(flag);
}

bool WazaSequence::LoadData(u8* data) {
    MainSequenceEntry main(this, &data);
    WazaHeader* hdr;
    ModelSequence* ms;
    SequenceEntry* e;
    u16 i;

    if (m_owner == 0) {
        return false;
    }
    hdr = (WazaHeader*)data;
    data = (u8*)hdr + 0x20;
    m_numEntries = hdr->count - 1;
    m_section = hdr->section;
    if (hdr->version >= 6) {
        u16 d = hdr->distortion;
        m_distortion = __OSu16tof32(&d) / 65535.0f;
    } else {
        m_distortion = 1.0f;
    }
    ms = AsModel(m_owner);
    if (ms != 0) {
        switch (m_section) {
        case 11:
            if (ms->m_maxSection < m_section) {
                m_section = 0;
            }
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            if (ms->m_maxSection < m_section) {
                m_section = 1;
            }
            break;
        }
    }
    m_flags = hdr->flags;
    m_partKind = hdr->partKind;
    data = Align32(data);
    if (hdr->version <= 3) {
        m_flags |= 0x78;
    }
    if (hdr->version <= 5) {
        m_flags &= 0xFFE07FFF;
    }
    if (hdr->camera != 0) {
        s32 id = wazaSequenceSysGetResID();
        loadCamera(hdr->camera, 20000, id);
        GSresIsUniqueID(20000, id, 0);
        if (GSresGetResource(20000, id) != 0) {
            m_camera = id;
        }
        data = data + (((u32)hdr->cameraSize + 0x1F) & ~0x1F);
    } else {
        m_camera = 0;
    }
    if (m_numEntries != 0) {
        for (i = 0; i < m_numEntries; i++) {
            switch (GC_AT(u32, data, 4)) {
            case 1:
                e = (GC_NEW_NOTE(sizeof(CameraEntry), 56) new CameraEntry(this, &data));
                break;
            case 2:
                e = (GC_NEW_NOTE(sizeof(ModelEntry), 80) new ModelEntry(this, &data));
                break;
            case 3:
                e = (GC_NEW_NOTE(sizeof(ParticleEntry), 68) new ParticleEntry(this, &data));
                break;
            case 4:
                e = (GC_NEW_NOTE(sizeof(EffectEntry), 68) new EffectEntry(this, &data));
                break;
            case 5:
                e = (GC_NEW_NOTE(sizeof(SoundEntry), 64) new SoundEntry(this, &data));
                break;
            case 6:
                e = (GC_NEW_NOTE(sizeof(EventEntry), 52) new EventEntry(this, &data));
                break;
            case 7:
                e = (GC_NEW_NOTE(sizeof(LensFlareEntry), 60) new LensFlareEntry(this, &data));
                break;
            default:
                return false;
            }
            e->Link();
        }
        e = m_entries;
        m_duration = 0.0f;
        for (; e != 0; e = e->m_next) {
            if (e->m_start < m_duration) {
                m_duration = e->m_start;
            }
        }
        if (m_duration < 0.0f) {
            m_duration = -m_duration;
            for (e = m_entries; e != 0; e = e->m_next) {
                e->m_start += m_duration;
                e->m_nextTime += m_duration;
            }
        }
    }
    return true;
}

extern "C" {

void WazaSequence_Start(void* p, bool camera) {
    WazaSequence* seq = (WazaSequence*)p;
    if (seq != 0 && wazaSequenceSysIsValidWaza(seq)) {
        seq->Start(camera);
    }
}

void WazaSequence_Stop(WazaSequence* seq) {
    if (seq != 0 && wazaSequenceSysIsValidWaza(seq)) {
        seq->m_finished = 1;
    }
}

void WazaSequence_Free(WazaSequence* seq) {
    if (seq != 0 && wazaSequenceSysIsValidWaza(seq)) {
        delete seq;
    }
}

static inline WazaSequence* checkSeq(WazaSequence* seq) {
    if (seq == 0) {
        return 0;
    }
    if (seq->m_error != 0) {
        delete seq;
        seq = 0;
    }
    return seq;
}

WazaSequence* Sequence_LoadWaza(NullSequence* owner, u16 wazaID, u8 kind, u8 variation) {
    return checkSeq((GC_NEW_NOTE(sizeof(WazaSequence), 48) new WazaSequence(owner, wazaID, kind, variation)));
}

bool WazaSequence_IsActive(WazaSequence* seq) {
    if (seq == 0) {
        return false;
    }
    if (wazaSequenceSysIsValidWaza(seq)) {
        return seq->IsActive();
    }
    return false;
}

static f32 WazaSequence_GetCurrentTimeUnused(WazaSequence* seq) {
    if (seq == 0) {
        return 0.0f;
    }
    return seq->m_time;
}

}
