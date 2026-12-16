#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_8950494327414468409);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3019436917503174094);
void car_H_mod_fun(double *state, double *out_5606868741528761442);
void car_f_fun(double *state, double dt, double *out_4237026340684649030);
void car_F_fun(double *state, double dt, double *out_7082801138223635677);
void car_h_25(double *state, double *unused, double *out_7278452493347930469);
void car_H_25(double *state, double *unused, double *out_5101534299328464730);
void car_h_24(double *state, double *unused, double *out_9139610308411192122);
void car_H_24(double *state, double *unused, double *out_1099822220697956097);
void car_h_30(double *state, double *unused, double *out_7003258431063424580);
void car_H_30(double *state, double *unused, double *out_1815156042163152025);
void car_h_26(double *state, double *unused, double *out_7830808263914381399);
void car_H_26(double *state, double *unused, double *out_2601349053416703999);
void car_h_27(double *state, double *unused, double *out_7948356486458762908);
void car_H_27(double *state, double *unused, double *out_359607269637272886);
void car_h_29(double *state, double *unused, double *out_3037828823001900383);
void car_H_29(double *state, double *unused, double *out_2325387386477544209);
void car_h_28(double *state, double *unused, double *out_3090614840524896341);
void car_H_28(double *state, double *unused, double *out_2757011630591986365);
void car_h_31(double *state, double *unused, double *out_1859264791335920713);
void car_H_31(double *state, double *unused, double *out_1975140951183352523);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}