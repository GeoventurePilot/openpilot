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
void car_err_fun(double *nom_x, double *delta_x, double *out_8098025189238923641);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8950355974074464395);
void car_H_mod_fun(double *state, double *out_3279200668186331229);
void car_f_fun(double *state, double dt, double *out_6394478255566364128);
void car_F_fun(double *state, double dt, double *out_3616668041630388740);
void car_h_25(double *state, double *unused, double *out_8202644163874573444);
void car_H_25(double *state, double *unused, double *out_5913987557725906008);
void car_h_24(double *state, double *unused, double *out_6445627131882711154);
void car_H_24(double *state, double *unused, double *out_8086637156731405574);
void car_h_30(double *state, double *unused, double *out_663612855228380305);
void car_H_30(double *state, double *unused, double *out_8005060185856037410);
void car_h_26(double *state, double *unused, double *out_5438906580504814085);
void car_H_26(double *state, double *unused, double *out_8791253197109589384);
void car_h_27(double *state, double *unused, double *out_5390092060604720061);
void car_H_27(double *state, double *unused, double *out_8218089816669570989);
void car_h_29(double *state, double *unused, double *out_5665286122889225950);
void car_H_29(double *state, double *unused, double *out_8515291530170429594);
void car_h_28(double *state, double *unused, double *out_1612670643188345718);
void car_H_28(double *state, double *unused, double *out_7967822271973795771);
void car_h_31(double *state, double *unused, double *out_2559307197411610545);
void car_H_31(double *state, double *unused, double *out_5883341595848945580);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}