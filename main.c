#include "Timer.h"
#include "lcd.h"
#include "open_interface.h"
#include "movement.h"
#include "cyBot_Scan.h"
#include "cyBot_uart.h"
#include "uart.h"
#include "uart-interrupt.h"
#include "button.h"
#include <stdbool.h>
#include "driverlib/interrupt.h"
#include <stdio.h>
#include <math.h>
#include "adc.h"
#include "ping.h"
#include <stdlib.h>
#include "servo.h"
#include "scan.h"
#include "music.h"

int checkForBump(oi_t *sensor_data){
    char buffer[50];
     if(sensor_data -> bumpRight){

         oi_update(sensor_data);
         oi_setWheels(0,0);
         sprintf(buffer, "BUMP RIGHT\n");
         lcd_printf(buffer);
         uart_sendStr(buffer);
         timer_waitMillis(1000);
         return 1;
     }

     if(sensor_data -> bumpLeft){
         oi_update(sensor_data);
         oi_setWheels(0,0);
         sprintf(buffer, "BUMP LEFT\n");
         lcd_printf(buffer);
         uart_sendStr(buffer);
         timer_waitMillis(1000);
         return 1;
      }
     return 0;
}

int checkForCliff(oi_t *sensor_data){
    //char buffer[50];

    if(sensor_data -> cliffLeft){

        oi_update(sensor_data);
         oi_setWheels(0,0);
          timer_waitMillis(1000);
          return 1;

        }

    else if(sensor_data -> cliffFrontLeft){

        oi_update(sensor_data);
          oi_setWheels(0,0);
          timer_waitMillis(1000);
          return 1;

    }

    else if(sensor_data -> cliffFrontRight){

        oi_update(sensor_data);
               oi_setWheels(0,0);
               timer_waitMillis(1000);
               return 1;

         }

    else if(sensor_data -> cliffRight){

        oi_update(sensor_data);
                    oi_setWheels(0,0);
                    timer_waitMillis(1000);
                    return 1;

              }
    return 0;
}


int checkOutOfBounds(oi_t *sensor_data){
    char buffer[50];

    if(sensor_data->cliffLeftSignal >= 2750){

        oi_update(sensor_data);
        oi_setWheels(0,0);
        sprintf(buffer, "Out of Bounds - Cliff Left\n");
        lcd_printf(buffer);
        uart_sendStr(buffer);
        timer_waitMillis(1000);
        return 1;

    }

    else if(sensor_data->cliffFrontLeftSignal >= 2750){

        oi_update(sensor_data);
        oi_setWheels(0,0);
        sprintf(buffer, "Out of Bounds - Cliff Front Left\n");
        lcd_printf(buffer);
        uart_sendStr(buffer);
        timer_waitMillis(1000);
        return 1;

    }

    else if(sensor_data->cliffFrontRightSignal >= 2750){

        oi_update(sensor_data);
        oi_setWheels(0,0);
        sprintf(buffer, "Out of Bounds - Cliff Front Right\n");
        lcd_printf(buffer);
        uart_sendStr(buffer);
        timer_waitMillis(1000);
        return 1;

    }

    else if(sensor_data->cliffRightSignal >= 2750){

        oi_update(sensor_data);
        oi_setWheels(0,0);
        sprintf(buffer, "Out of Bounds - Cliff Right\n");
        lcd_printf(buffer);
        uart_sendStr(buffer);
        timer_waitMillis(1000);
        return 1;


    }

    return 0;
}

int checkHole(oi_t *sensor_data){
    char buffer[50];

    if(sensor_data->cliffLeftSignal <= 100 ){

        oi_update(sensor_data);
            oi_setWheels(0,0);
            sprintf(buffer, "HOLE - Cliff Left\n");
            lcd_printf(buffer);
            uart_sendStr(buffer);
            return 1;


        }

        else if(sensor_data->cliffFrontLeftSignal <= 100 ){

            oi_update(sensor_data);
                    sprintf(buffer, "HOLE - Cliff Front Left\n");
                    lcd_printf(buffer);
                    uart_sendStr(buffer);
                    return 1;


                }

        else if(sensor_data->cliffFrontRightSignal <= 100 ){

            oi_update(sensor_data);
                    sprintf(buffer, "HOLE - Cliff Front Right\n");
                    lcd_printf(buffer);
                    uart_sendStr(buffer);
                    return 1;


               }

        else if(sensor_data->cliffRightSignal <= 100 ){

            oi_update(sensor_data);
                    sprintf(buffer, "HOLE - Cliff Right\n");
                    lcd_printf(buffer);
                    uart_sendStr(buffer);
                    return 1;

               }

        return 0;

}

int main(void){

    char received = ' ';
    int data = 0;
    oi_t *sensor_data = oi_alloc();
    oi_init(sensor_data);
    button_init();
    uart_init();
  //  uart_interrupt_init();
    timer_init();
    adc_init();
    ping_init();
    lcd_init();
    servo_init();

    oi_setWheels(0, 0);


    char buffer[50];


    while(received != 'l') {
        received = uart_receive();
    }

    sprintf(buffer, "%c", received);

     lcd_printf(buffer);

//    sprintf(buffer, "\r\n");
//    uart_sendStr(buffer);

    while(1) {
        oi_update(sensor_data);
        received = ' ';
        received = uart_receive();
        //puart_sendChar(received);

        if(received == 'w') {
            if(!(checkHole(sensor_data) || checkForCliff(sensor_data) || checkOutOfBounds(sensor_data) || checkForBump(sensor_data))){
                move_forward(sensor_data, 75);
                sprintf(buffer, "7.5 CM forward\n");
                uart_sendStr(buffer);
                lcd_printf(buffer);
            }

        }
        else if(received == 't') {
                   if(!(checkHole(sensor_data) || checkForCliff(sensor_data) || checkOutOfBounds(sensor_data) || checkForBump(sensor_data))){
                       move_forward(sensor_data, 25);
                       sprintf(buffer, "2.5 CM forward\n");
                       uart_sendStr(buffer);
                       lcd_printf(buffer);
                   }

               }

        else if(received == 's') {

                move_backward(sensor_data, 50);
                sprintf(buffer, "5CM backward\n");
                uart_sendStr(buffer);
                lcd_printf(buffer);

        }

        else if(received == 'a') {

                turn_left(sensor_data, 5);
                sprintf(buffer, "5 degrees turn left\n");
                uart_sendStr(buffer);
                lcd_printf(buffer);

        }

        else if(received == 'd') {

                turn_right(sensor_data, 5);
                sprintf(buffer, "5 degrees turn right\n");
                uart_sendStr(buffer);
                lcd_printf(buffer);

        }

        else if(received == 'q') {
            turn_left(sensor_data, 90);
            sprintf(buffer, "90 degrees turn left\n");
            uart_sendStr(buffer);
            lcd_printf(buffer);
        }

        else if(received == 'e') {
            turn_right(sensor_data, 90);
            sprintf(buffer, "90 degrees turn right\n");
            uart_sendStr(buffer);
            lcd_printf(buffer);
        }

        else if(received == 'm') {
//            sprintf(buffer, "\r\nScanning!\r\n");
//            uart_sendStr(buffer);
//            lcd_printf(buffer);
            sprintf(buffer, "GOT SCAN \n");
            //uart_sendStr(buffer);
            lcd_printf(buffer);
            int angle;
            for(angle = 0; angle <= 180; angle+=2) {
                double distance = scan(angle);
                sprintf(buffer, "%d %f \n \r", angle, distance);
                uart_sendStr(buffer);

            }
            sprintf(buffer, "END\n");
             uart_sendStr(buffer);
//             sprintf(buffer, "\n");
//                  uart_sendStr(buffer);
            servo_move(0);
        }

        else if(received == 'o') {
            sprintf(buffer, "TARGET SPOTTED!\n");
            lcd_printf(buffer);
            uart_sendStr(buffer);
        }

        else if(received == 'p') {
            turn_right(sensor_data, 90);
            turn_right(sensor_data, 90);
            turn_right(sensor_data, 90);
            turn_right(sensor_data, 90);
            sprintf(buffer, "DEFUSED!\n");
            lcd_printf(buffer);
            uart_sendStr(buffer);
            load_songs();
            oi_play_song(FIGHT_SONG1);
            oi_free(sensor_data);
            break;
        }

        else if(received == '5'){
            data = sensor_data -> cliffLeftSignal;
            sprintf(buffer, "%d left cliff signal\n",data);
            uart_sendStr(buffer);
            oi_update(sensor_data);
        }

        else if(received == '6'){
                    data = sensor_data -> cliffFrontLeftSignal;
                    sprintf(buffer, "%d front left cliff signal\n",data);
                    uart_sendStr(buffer);
                    oi_update(sensor_data);
                }

        else if(received == '7'){
                    data = sensor_data -> cliffFrontRightSignal;
                    sprintf(buffer, "%d front right cliff signal\n",data);
                    uart_sendStr(buffer);
                    oi_update(sensor_data);
                }

        else if(received == '8'){
                    data = sensor_data -> cliffRightSignal;
                    sprintf(buffer, "%d right cliff signal\n",data);
                    uart_sendStr(buffer);
                    oi_update(sensor_data);
                }



   }

}
