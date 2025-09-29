#include "movement.h"
#include "open_interface.h"

double move_forward(oi_t*sensor_data, double distance_mm){
    double sum = 0; // distance member in oi_t struct is type double
    oi_setWheels(250,250); //move forward at full speed
        while (sum < distance_mm) {
            oi_update(sensor_data);
            sum += sensor_data -> distance; // use -> notation since pointer
        }
    oi_setWheels(0,0); //stop
    return sum;
}

double move_backward(oi_t*sensor_data, double distance_mm){
    double sum = 0; // distance member in oi_t struct is type double
    oi_setWheels(-250,-250); //move forward at full speed
        while (sum < distance_mm) {
            oi_update(sensor_data);
            sum -= sensor_data -> distance; // use -> notation since pointer
        }
    oi_setWheels(0,0); //stop
    return sum;
}

double turn_right(oi_t*sensor_data, double degrees){
    double sum = 0; // distance member in oi_t struct is type double
    oi_setWheels(-50,50); //move forward at full speed
        while (sum < degrees) {
            oi_update(sensor_data);
            sum -= sensor_data -> angle; // use -> notation since pointer
        }
    oi_setWheels(0,0); //stop
    return sum;
}

double turn_left(oi_t*sensor_data, double degrees){
    double sum = 0; // distance member in oi_t struct is type double
    oi_setWheels(50,-50); //move forward at full speed
        while (sum < degrees) {
            oi_update(sensor_data);
            sum += sensor_data -> angle; // use -> notation since pointer
        }
    oi_setWheels(0,0); //stop
    return sum;
}

double move_collision(oi_t *sensor_data, double distance_mm){
    double sum = 0; // distance member in oi_t struct is type double
    oi_setWheels(500,500); //move forward at full speed
        while (sum < distance_mm) {
            oi_update(sensor_data);
            sum += sensor_data -> distance; // use -> notation since pointer
            if(sensor_data->bumpLeft){
                oi_setWheels(0,0);
                move_backward(sensor_data, 150);
                turn_right(sensor_data, 90);
                move_forward(sensor_data, 250);
                turn_left(sensor_data, 90);
                move_forward(sensor_data, distance_mm-sum+150);
            }
            else if(sensor_data->bumpRight){
                oi_setWheels(0,0);
                move_backward(sensor_data, 150);
                turn_left(sensor_data, 90);
                move_forward(sensor_data, 250);
                turn_right(sensor_data, 90);
                move_forward(sensor_data, distance_mm-sum+150);
            }
            else if(sensor_data->bumpRight&&sensor_data->bumpLeft){
                oi_setWheels(0,0);
                move_backward(sensor_data, 150);
                turn_left(sensor_data, 90);
                move_forward(sensor_data, 250);
                turn_right(sensor_data, 90);
                move_forward(sensor_data, distance_mm-sum+150);
            }
        }
    oi_setWheels(0,0); //stop

    return sum;
}
