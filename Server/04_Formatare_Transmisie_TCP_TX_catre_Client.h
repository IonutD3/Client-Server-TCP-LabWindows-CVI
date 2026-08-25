/*
 * Construieste si transmite pachetul Server -> Client.
 * Campurile sunt, in ordine: regim, Te, referinta, Y_TR anterior si Y_TR.
 */
int transmisie_catre_client(void)
{
    char transmitBuf[512] = {0};
    char buffsend1[512];

    GetCtrlVal(g_hmainPanel, MAINPNL_REFERINTA, &server_Refk);
    GetCtrlVal(g_hmainPanel, MAINPNL_TE, &server_Te);
    GetCtrlVal(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, &var_A_M);
    
    //Pachetul de date catre Client
    Fmt(buffsend1, "%s<%f[w10]", var_A_M);
    strcat(buffsend1, " ");
    strcpy(transmitBuf, buffsend1);

    Fmt(buffsend1, "%s<%f[w10]", server_Te);
    strcat(buffsend1, " ");
    strcat(transmitBuf, buffsend1);

    Fmt(buffsend1, "%s<%f[w10]", server_Refk);
    strcat(buffsend1, " ");
    strcat(transmitBuf, buffsend1);

    Fmt(buffsend1, "%s<%f[w10]", Y_TR_k_1);
    strcat(buffsend1, " ");
    strcat(transmitBuf, buffsend1);

    Fmt(buffsend1, "%s<%f[w10]", Y_TR);
    strcat(buffsend1, " ");
    strcat(transmitBuf, buffsend1);

    SetCtrlVal(g_hmainPanel, MAINPNL_TRANSMIT, transmitBuf);

    if (ServerTCPWrite(g_hconversation, transmitBuf, strlen(transmitBuf), 1000) < 0)
        SetCtrlVal(g_hmainPanel, MAINPNL_TRANSMIT, "Eroare la transmitere\n");

    return 0;
}
