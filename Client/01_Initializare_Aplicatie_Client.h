/*
 * Callback pentru butonul de pornire/initializare al Clientului.
 * In varianta actuala, logica de esantionare este pornita de datele
 * primite de la Server, iar callback-ul ramane rezervat pentru extensii.
 */
int CVICALLBACK Start_Aplicatie_Client(int panel, int control, int event,
                                       void *callbackData, int eventData1, int eventData2)
{
    switch (event)
    {
        case EVENT_COMMIT:

            break;
    }

    return 0;
}
