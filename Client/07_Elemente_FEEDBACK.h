/*
 * Calculeaza iesirea regulatorului PID discret folosind ecuatia recurenta
 * obtinuta din parametrii Kr, Ti, Td si alpha.
 */
double iesire_PID(double E)
{
    double local_yPIDk;

    local_yPIDk = -a1 * Y_PID_k_1 - a2 * Y_PID_k_2 + b0 * E + b1 * E_k_1 + b2 * E_k_2;

    return local_yPIDk;
}

/* Recalculeaza coeficientii PID din valorile introduse in interfata. */
void update_pid_vars(void)
{
    GetCtrlVal(g_hmainPanel, MAINPNL_Kr, &Kr);
    GetCtrlVal(g_hmainPanel, MAINPNL_Ti, &Ti);
    if (Ti < 0.009999)
        Ti = 0.01;

    GetCtrlVal(g_hmainPanel, MAINPNL_Td, &Td);
    GetCtrlVal(g_hmainPanel, MAINPNL_Alpha, &alpha);

    p0 = Kr * ((4 / (client_Te * client_Te)) * (alpha * Td * Ti + Ti * Td) + (2 / client_Te) * (Ti + alpha * Td) + 1);
    p1 = Kr * (-(8 / (client_Te * client_Te)) * (alpha * Td * Ti + Td * Ti) + 2);
    p2 = Kr * ((4 / (client_Te * client_Te)) * (alpha * Td * Ti + Ti * Td) - (2 / client_Te) * (Ti + alpha * Td) + 1);

    q0 = (4 / (client_Te * client_Te)) * Ti * alpha * Td + (2 / client_Te) * Ti;
    q1 = -(8 / (client_Te * client_Te)) * Ti * alpha * Td;
    q2 = (4 / (client_Te * client_Te)) * Ti * alpha * Td - (2 / client_Te) * Ti;

    a1 = q1 / q0;
    a2 = q2 / q0;
    b0 = p0 / q0;
    b1 = p1 / q0;
    b2 = p2 / q0;
}
