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
void car_err_fun(double *nom_x, double *delta_x, double *out_3746878990916785739);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8090486662620668206);
void car_H_mod_fun(double *state, double *out_6037431612228585884);
void car_f_fun(double *state, double dt, double *out_9076292542619268881);
void car_F_fun(double *state, double dt, double *out_2795879171862204836);
void car_h_25(double *state, double *unused, double *out_4989955149624613409);
void car_H_25(double *state, double *unused, double *out_7505620636296300892);
void car_h_24(double *state, double *unused, double *out_4246088315710879739);
void car_H_24(double *state, double *unused, double *out_4740090757562089298);
void car_h_30(double *state, double *unused, double *out_2891317501129435776);
void car_H_30(double *state, double *unused, double *out_6413427107285642526);
void car_h_26(double *state, double *unused, double *out_2110355766531409869);
void car_H_26(double *state, double *unused, double *out_7199620118539194500);
void car_h_27(double *state, double *unused, double *out_4386639264948135892);
void car_H_27(double *state, double *unused, double *out_8637021178469585743);
void car_h_29(double *state, double *unused, double *out_4543825933299265037);
void car_H_29(double *state, double *unused, double *out_6923658451600034710);
void car_h_28(double *state, double *unused, double *out_5330149117849798327);
void car_H_28(double *state, double *unused, double *out_1841259434530504136);
void car_h_31(double *state, double *unused, double *out_7937681139980098370);
void car_H_31(double *state, double *unused, double *out_6573412016305843024);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}