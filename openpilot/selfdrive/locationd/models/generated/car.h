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
void car_err_fun(double *nom_x, double *delta_x, double *out_7762549001525600101);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3973380111575564514);
void car_H_mod_fun(double *state, double *out_1944676874879060618);
void car_f_fun(double *state, double dt, double *out_8822741803258214482);
void car_F_fun(double *state, double dt, double *out_4164824178409452139);
void car_h_25(double *state, double *unused, double *out_3976946419036393673);
void car_H_25(double *state, double *unused, double *out_1578303775110431059);
void car_h_24(double *state, double *unused, double *out_1130994262625792187);
void car_H_24(double *state, double *unused, double *out_7389689406133208024);
void car_h_30(double *state, double *unused, double *out_8302683614702023640);
void car_H_30(double *state, double *unused, double *out_2949392555017177139);
void car_h_26(double *state, double *unused, double *out_2011304522016206824);
void car_H_26(double *state, double *unused, double *out_2163199543763625165);
void car_h_27(double *state, double *unused, double *out_1024726848624451972);
void car_H_27(double *state, double *unused, double *out_725798483833233922);
void car_h_29(double *state, double *unused, double *out_1299920910908957861);
void car_H_29(double *state, double *unused, double *out_2439161210702784955);
void car_h_28(double *state, double *unused, double *out_81216995722789537);
void car_H_28(double *state, double *unused, double *out_475530939137458704);
void car_h_31(double *state, double *unused, double *out_7614395947290416023);
void car_H_31(double *state, double *unused, double *out_1608949736987391487);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}