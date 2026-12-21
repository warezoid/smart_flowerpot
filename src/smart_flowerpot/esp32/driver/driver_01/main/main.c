#include "bottom_vent.h"

void app_main(void){
//init
    bottom_vent_init();
    bottom_vent_dataset_t bottom_vent_sys = bottom_vent_init_dataset();

//loop
    while(1){
        printf("\033[H\033[J");
        bottom_vent_print(&bottom_vent_sys);
        bottom_vent_fsm(&bottom_vent_sys);

        char line[3] = {0};
        if(fgets(line, sizeof(line), stdin) != NULL){
            if (line[0] == '1') {
                bottom_vent_sys.io_byte = (bottom_vent_sys.io_byte & 0xFC) | 0x01;    //open - bottom vent
                printf("COMMAND: VENT OPEN\n");
            }
            else if (line[0] == '0') {
                bottom_vent_sys.io_byte = (bottom_vent_sys.io_byte & 0xFC) | 0x02;    //close - bottom vent
                printf("COMMAND: VENT CLOSE\n");
            }
        }

        vTaskDelay(pdMS_TO_TICKS(100));
        //vTaskDelay(pdMS_TO_TICKS(1));
    }
}
