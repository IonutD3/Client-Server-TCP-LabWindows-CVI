/* Calculeaza iesirea procesului tehnologic discretizat. */
double iesire_Proces(double u, double u_Procesk_1)
{
    double iesire_proces;
    local_yk1 = local_yk1_1 + C1_1 * (u - local_yk1_1) + C1_2 * (u - u_Procesk_1);
    local_yk2 = local_yk2_1 + C2_1 * (local_yk1 - local_yk2_1);
    iesire_proces = local_yk2;
    return iesire_proces;
}

/* Calculeaza iesirea elementului de executie de tip dipol. */
double iesire_EE_dipol(double u, double u_Procesk_1)
{
    double iesire;
    iesire = Y_EE_k_1 + C_1_dipol_EE * (u - Y_EE_k_1) + C_2_dipol_EE * (u - u_Procesk_1);
    return iesire;
}

/* Calculeaza iesirea traductorului aperiodic de ordinul intai. */
double iesire_Tr_element_aperiodic(double u)
{
    double iesire;
    iesire = Y_TR_k_1 + C_aperiodic_TR * (u - Y_TR_k_1);
    return iesire;
}

/* Salveaza valorile curente pentru urmatorul pas de esantionare. */
void update_param(void)
{
    //IT-instalatie tehnologica
    Y_IT_k_1 = Y_IT;
    local_yk1_1 = local_yk1;
    local_yk2_1 = local_yk2;
    //EE-element de executie
    Y_EE_k_2 = Y_EE_k_1;
    Y_EE_k_1 = Y_EE;
    //TR-traductor
    Y_TR_k_1 = Y_TR;
}
