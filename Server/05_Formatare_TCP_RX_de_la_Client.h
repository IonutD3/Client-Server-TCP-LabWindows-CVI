/* Functii ale modelului procesului folosite dupa receptia comenzii. */
double iesire_EE_dipol();
double iesire_Proces();
double iesire_Tr_element_aperiodic();
void update_valori(void);

/*
 * Citeste pachetul Client -> Server si executa modelul procesului.
 * Cele patru campuri sunt: referinta, Te, PID curent si PID anterior.
 */
int receptie_de_la_client(char receiveBuf[256], int dataSize)
{
    if ((dataSize = ServerTCPRead(g_hconversation, receiveBuf, dataSize, 10)) < 0)
    {
        SetCtrlVal(g_hmainPanel, MAINPNL_RECEIVE, "Eroare la receptie\n");
    }
    else
    {
        receiveBuf[dataSize] = '\0';
        ResetTextBox(g_hmainPanel, MAINPNL_RECEIVE, "");
        SetCtrlVal(g_hmainPanel, MAINPNL_RECEIVE, receiveBuf);

        /* Extrage campurile la aceleasi pozitii folosite de Client. */
        Scan(&receiveBuf[0], "%s>%f[w10]", &server_Refk);
        Scan(&receiveBuf[11], "%s>%f[w10]", &server_Te);
        Scan(&receiveBuf[22], "%s>%f[w10]", &Y_PID);
        Scan(&receiveBuf[33], "%s>%f[w10]", &Y_PID_k_1);

        SetCtrlVal (g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, var_A_M);
        SetCtrlVal(g_hmainPanel, MAINPNL_REFERINTA, server_Refk);
        SetCtrlVal(g_hmainPanel, MAINPNL_TE, server_Te);

        GetCtrlVal(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, &var_A_M);
        GetCtrlVal(g_hmainPanel, MAINPNL_TE, &server_Te);
        GetCtrlVal(g_hmainPanel, MAINPNL_REFERINTA, &server_Refk);

        /* Modelul este format din element de executie, proces si traductor. */
        uk = server_Refk;
        Y_EE = iesire_EE_dipol(Y_PID, Y_PID_k_1);
        Y_IT = iesire_Proces(Y_EE, Y_EE_k_1);
        Y_TR = iesire_Tr_element_aperiodic(Y_IT);

        // Afisare Referinta
        PlotLine(g_hmainPanel, MAINPNL_GRAPH, tk_1, uk_1, tk, uk, VAL_BLUE);
        //Afisare raspuns proces
        PlotLine(g_hmainPanel, MAINPNL_GRAPH, tk_1, Y_TR_k_1, tk, Y_TR, VAL_RED);
        //Afisare raspuns solutie de control PID
	//PlotLine (g_hmainPanel, MAINPNL_GRAPH, tk_1,Y_PID_k_1 , tk,Y_PID , VAL_GREEN);

        uk_2 = uk_1;
        uk_1 = uk;
        tk_1 = tk;
        tk = tk + server_Te;

        transmisie_catre_client();
        update_param();
        animatie_Bazin();
    }

    return 0;
}
