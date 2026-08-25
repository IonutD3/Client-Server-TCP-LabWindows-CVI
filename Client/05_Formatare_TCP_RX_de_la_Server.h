/* Actualizeaza parametrii PID cititi din interfata Clientului. */
void update_pid_vars(void);

/*
 * Citeste pachetul primit de la Server si actualizeaza starea Clientului.
 * Formatul asteptat are cinci campuri de cate 10 caractere, separate prin
 * spatii: regim, Te, referinta, Y_TR anterior si Y_TR curent.
 */
int receptie_de_la_server(char receiveBuf[256], int dataSize)
{
    if ((dataSize = ClientTCPRead(g_hconversation, receiveBuf, dataSize, 10)) < 0)
    {
        SetCtrlVal(g_hmainPanel, MAINPNL_RECEIVE, "Eroare la receptie\n");
    }
    else
    {
        receiveBuf[dataSize] = '\0';
        ResetTextBox(g_hmainPanel, MAINPNL_RECEIVE, "");
        SetCtrlVal(g_hmainPanel, MAINPNL_RECEIVE, receiveBuf);

        /* Extrage campurile protocolului la pozitiile folosite de Server. */
        Scan(&receiveBuf[0], "%s>%f[w10]", &var_A_M);
        Scan(&receiveBuf[11], "%s>%f[w10]", &client_Te);
        Scan(&receiveBuf[22], "%s>%f[w10]", &client_Refk);
        Scan(&receiveBuf[33], "%s>%f[w10]", &Y_TR_k_1);
        Scan(&receiveBuf[44], "%s>%f[w10]", &Y_TR);

        SetCtrlVal(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, var_A_M);
        SetCtrlVal(g_hmainPanel, MAINPNL_REFERINTA, client_Refk);
        SetCtrlVal(g_hmainPanel, MAINPNL_TE, client_Te);

        if (var_A_M == 0)
        {
            /* In automat, Clientul calculeaza local regulatorul PID. */
            SetCtrlAttribute(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, ATTR_DIMMED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_REFERINTA, ATTR_DIMMED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TE, ATTR_DIMMED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_Kr, ATTR_DIMMED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_Ti, ATTR_DIMMED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_Td, ATTR_DIMMED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_Alpha, ATTR_DIMMED, 0);
            SetCtrlVal(g_hmainPanel, MAINPNL_LED, 1);

            SetCtrlAttribute(g_hmainPanel, MAINPNL_TIMER_CLIENT, ATTR_INTERVAL, client_Te);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TIMER_CLIENT, ATTR_ENABLED, 1);
        }
        else
        {
            /* In manual, Serverul executa modelul procesului. */
            uk = client_Refk;
            // Afisare Referinta
            PlotLine(g_hmainPanel, MAINPNL_GRAPH, tk_1, uk_1, tk, uk, VAL_BLUE);
            //Afisare raspuns proces
            PlotLine(g_hmainPanel, MAINPNL_GRAPH, tk_1, Y_TR_k_1, tk, Y_TR, VAL_RED);

            uk_2 = uk_1;
            uk_1 = uk;
            tk_1 = tk;
            tk = tk + client_Te;

            SetCtrlAttribute(g_hmainPanel, MAINPNL_AUTOMAT_MANUAL, ATTR_DIMMED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_REFERINTA, ATTR_DIMMED, 1);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TE, ATTR_DIMMED, 1);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_Kr, ATTR_DIMMED, 1);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_Ti, ATTR_DIMMED, 1);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_Td, ATTR_DIMMED, 1);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_Alpha, ATTR_DIMMED, 1);

            SetCtrlVal(g_hmainPanel, MAINPNL_LED, 0);
            SetCtrlAttribute(g_hmainPanel, MAINPNL_TIMER_CLIENT, ATTR_ENABLED, 0);
        }
    }

    return 0;
}
