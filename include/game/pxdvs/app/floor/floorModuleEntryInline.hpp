inline FloorModuleEntry* FloorModuleEntry::getNext() const {
    return next;
}

inline bool FloorModuleEntry::isBlock() const {
    return blocked;
}

inline FloorModuleType FloorModuleEntry::getType() const {
    return type;
}

inline u32 FloorModuleEntry::getGroupID() const {
    return groupID;
}

inline FloorModuleEntry* FloorModuleEntry::getPrev() const {
    return prev;
}

inline FloorModuleInterface* FloorModuleEntry::getModuleInterface() {
    if ((s32) type == 0) {
        return (FloorModuleInterface*)module;
    }
    return NULL;
}

inline u32 FloorModuleEntry::getHandle() const {
    return handle;
}

inline void FloorModuleEntry::setHandle(u32 newHandle) {
    handle = newHandle;
}

inline u32 FloorModuleList::getNewHandle() {
    u32 temp_r4;

    nextHandle = nextHandle + 1;
    temp_r4 = nextHandle;
    if (temp_r4 == 0) {
        nextHandle = temp_r4 + 1;
    }
    return nextHandle;
}

inline void FloorModuleEntry::setPrev(FloorModuleEntry* entry) {
    prev = entry;
}

inline void FloorModuleEntry::setNext(FloorModuleEntry* entry) {
    next = entry;
}

inline u8 FloorModuleEntry::getPriority() const {
    return priority;
}

inline bool FloorModuleEntry::isEmpty() const {
    return handle == 0;
}

inline bool FloorModuleEntry::isTpcScript() const {
    return type == 2;
}

inline void FloorScriptModule::setIDs(u32 initID, u32 enterID, u32 exitID) {
    init.setID(initID);
    enter.setID(enterID);
    exit.setID(exitID);
}
