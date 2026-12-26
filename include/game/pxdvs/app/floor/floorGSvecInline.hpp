PC_KEEP_INLINE inline void GSvec::set(f32 _x, f32 _y, f32 _z) {
    x = _x;
    y = _y;
    z = _z;
}

PC_KEEP_INLINE inline void GSvec::clear() {
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
}

inline GSvec::GSvec() {}
