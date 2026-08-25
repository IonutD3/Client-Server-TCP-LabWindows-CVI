/**************************************************************************/
/* Fisier de includere generat din resursa de interfata LabWindows/CVI (UIR)              */
/*                                                                        */
/* ATENTIE: Acest fisier este generat de LabWindows/CVI. Nu modificati direct continutul.*/
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panouri si controale ale interfetei. */

#define  MAINPNL                          1       /* callback: MainPanelCB */
#define  MAINPNL_TRANSMIT                 2       /* tip control: textBox, callback: (none) */
#define  MAINPNL_STRING                   3       /* tip control: string, callback: (none) */
#define  MAINPNL_RECEIVE                  4       /* tip control: textBox, callback: (none) */
#define  MAINPNL_CONNECTED                5       /* tip control: LED, callback: (none) */
#define  MAINPNL_AUTOMAT_MANUAL           6       /* tip control: binary, callback: (none) */
#define  MAINPNL_CLEAR                    7       /* tip control: command, callback: ClearScreenCB */
#define  MAINPNL_CLIENT_NAME              8       /* tip control: string, callback: (none) */
#define  MAINPNL_GRAPH                    9       /* tip control: graph, callback: (none) */
#define  MAINPNL_CLIENT_IP                10      /* tip control: string, callback: (none) */
#define  MAINPNL_SERVER_NAME              11      /* tip control: string, callback: (none) */
#define  MAINPNL_SERVER_IP                12      /* tip control: string, callback: (none) */
#define  MAINPNL_DECORATION               13      /* tip control: deco, callback: (none) */
#define  MAINPNL_TEXTMSG                  14      /* tip control: textMsg, callback: (none) */
#define  MAINPNL_TE                       15      /* tip control: numeric, callback: (none) */
#define  MAINPNL_QUITBUTTON               16      /* tip control: command, callback: QuitCallback */
#define  MAINPNL_Alpha                    17      /* tip control: numeric, callback: (none) */
#define  MAINPNL_Td                       18      /* tip control: numeric, callback: (none) */
#define  MAINPNL_Ti                       19      /* tip control: numeric, callback: (none) */
#define  MAINPNL_Kr                       20      /* tip control: numeric, callback: (none) */
#define  MAINPNL_TIMER_CLIENT             21      /* tip control: timer, callback: esantionare_Client */
#define  MAINPNL_COMMANDBUTTON            22      /* tip control: command, callback: Start_Aplicatie_Client */
#define  MAINPNL_LED                      23      /* tip control: LED, callback: (none) */
#define  MAINPNL_REFERINTA                24      /* tip control: scale, callback: (none) */


     /* Tablouri de controale. */

          /* Nu exista tablouri de controale in resursa UIR. */


     /* Bare de meniu, meniuri si elemente de meniu. */

          /* Nu exista bare de meniu in resursa UIR. */


     /* Prototipuri pentru callback-uri. */

int  CVICALLBACK ClearScreenCB(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK esantionare_Client(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MainPanelCB(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK QuitCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Start_Aplicatie_Client(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif