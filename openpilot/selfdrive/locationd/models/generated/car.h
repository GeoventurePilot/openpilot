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
void car_err_fun(double *nom_x, double *delta_x, double *out_860840830033571849);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1114505452939939719);
void car_H_mod_fun(double *state, double *out_1040915776554096843);
void car_f_fun(double *state, double dt, double *out_8715310443956322634);
void car_F_fun(double *state, double dt, double *out_7981134568918220523);
void car_h_25(double *state, double *unused, double *out_2084653878947005957);
void car_H_25(double *state, double *unused, double *out_8152272449358140394);
void car_h_24(double *state, double *unused, double *out_4387485734713325319);
void car_H_24(double *state, double *unused, double *out_8121822025345911656);
void car_h_30(double *state, double *unused, double *out_1777029597481495695);
void car_H_30(double *state, double *unused, double *out_5766775294223803024);
void car_h_26(double *state, double *unused, double *out_6811133084323345713);
void car_H_26(double *state, double *unused, double *out_6552968305477354998);
void car_h_27(double *state, double *unused, double *out_3782309940308430180);
void car_H_27(double *state, double *unused, double *out_7990369365407746241);
void car_h_29(double *state, double *unused, double *out_4622011919932353451);
void car_H_29(double *state, double *unused, double *out_6277006638538195208);
void car_h_28(double *state, double *unused, double *out_601592267137118417);
void car_H_28(double *state, double *unused, double *out_8240636910103521459);
void car_h_31(double *state, double *unused, double *out_2005939754993181626);
void car_H_31(double *state, double *unused, double *out_8121626487481179966);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}