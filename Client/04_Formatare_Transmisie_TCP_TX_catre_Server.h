/*
 * Construieste si transmite pachetul Client -> Server.
 * Pachetul contine, in ordine: referinta, perioada de esantionare,
 * iesirea PID curenta si iesirea PID de la esantionarea anterioara.
 * Fiecare camp ocupa 10 caractere numerice si este separat printr-un spatiu.
 */
int transmisie_catre_server(void)
{
    char transmitBuf[512] = {0};
    char buffsend1[512];

    Fmt(buffsend1, "%s<%f[w10]", client_Refk);
    strcat(buffsend1, " ");
    strcpy(transmitBuf, buffsend1);

    Fmt(buffsend1, "%s<%f[w10]", client_Te);
    strcat(buffsend1, " ");
    strcat(transmitBuf, buffsend1);

    Fmt(buffsend1, "%s<%f[w10]", local_yPIDk);
    strcat(buffsend1, " ");
    strcat(transmitBuf, buffsend1);

    Fmt(buffsend1, "%s<%f[w10]", local_yPIDk_1);
    strcat(buffsend1, " ");
    strcat(transmitBuf, buffsend1);

    SetCtrlVal(g_hmainPanel, MAINPNL_TRANSMIT, transmitBuf);

    if (ClientTCPWrite(g_hconversation, transmitBuf,
                       strlen(transmitBuf), 1000) < 0)
    {
        SetCtrlVal(g_hmainPanel, MAINPNL_TRANSMIT, "Eroare la transmitere\n");
    }

    return 0;
}
