inline GSmtx GSmtx::makeIdentity() {
    GSmtx m;
    PSMTXIdentity(&m);
    return m;
}
