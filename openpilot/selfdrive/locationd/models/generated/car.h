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
void car_err_fun(double *nom_x, double *delta_x, double *out_7203924914561238191);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3478356880132374329);
void car_H_mod_fun(double *state, double *out_7879924857369668948);
void car_f_fun(double *state, double dt, double *out_781429326303469922);
void car_F_fun(double *state, double dt, double *out_6016593335754786005);
void car_h_25(double *state, double *unused, double *out_7409226513856488454);
void car_H_25(double *state, double *unused, double *out_4069796256449852717);
void car_h_24(double *state, double *unused, double *out_3793694745160072367);
void car_H_24(double *state, double *unused, double *out_799018608577854135);
void car_h_30(double *state, double *unused, double *out_5958595121227605287);
void car_H_30(double *state, double *unused, double *out_457900073677755481);
void car_h_26(double *state, double *unused, double *out_8157918176759859622);
void car_H_26(double *state, double *unused, double *out_328292937575796493);
void car_h_27(double *state, double *unused, double *out_5159232072294348074);
void car_H_27(double *state, double *unused, double *out_2632663385478180392);
void car_h_29(double *state, double *unused, double *out_7486475684821100684);
void car_H_29(double *state, double *unused, double *out_52331270636636703);
void car_h_28(double *state, double *unused, double *out_6076602515160982031);
void car_H_28(double *state, double *unused, double *out_5030067746432893871);
void car_h_31(double *state, double *unused, double *out_8010644671469852008);
void car_H_31(double *state, double *unused, double *out_297915164657554983);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}