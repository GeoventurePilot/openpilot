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
void car_err_fun(double *nom_x, double *delta_x, double *out_497415645018330134);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3377044295167924358);
void car_H_mod_fun(double *state, double *out_3792380849008232646);
void car_f_fun(double *state, double dt, double *out_4419248440206106960);
void car_F_fun(double *state, double dt, double *out_4179325007466431342);
void car_h_25(double *state, double *unused, double *out_9088161854593929033);
void car_H_25(double *state, double *unused, double *out_5096719959200204266);
void car_h_24(double *state, double *unused, double *out_4176869245947793441);
void car_H_24(double *state, double *unused, double *out_4131345226868990959);
void car_h_30(double *state, double *unused, double *out_7907950826486739416);
void car_H_30(double *state, double *unused, double *out_5226058906343444336);
void car_h_26(double *state, double *unused, double *out_7502007195778479515);
void car_H_26(double *state, double *unused, double *out_8838223278074260490);
void car_h_27(double *state, double *unused, double *out_1438816681282594691);
void car_H_27(double *state, double *unused, double *out_7400822218143869247);
void car_h_29(double *state, double *unused, double *out_5537119979561966555);
void car_H_29(double *state, double *unused, double *out_9114184945013420280);
void car_h_28(double *state, double *unused, double *out_8025958220420116160);
void car_H_28(double *state, double *unused, double *out_4250160111626600762);
void car_h_31(double *state, double *unused, double *out_5721132690861600233);
void car_H_31(double *state, double *unused, double *out_5066073997323243838);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}