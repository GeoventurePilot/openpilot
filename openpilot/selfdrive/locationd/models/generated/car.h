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
void car_err_fun(double *nom_x, double *delta_x, double *out_7642632548479684918);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3751050802728153800);
void car_H_mod_fun(double *state, double *out_2261670026293534376);
void car_f_fun(double *state, double dt, double *out_6818977347337400098);
void car_F_fun(double *state, double dt, double *out_761944255460908558);
void car_h_25(double *state, double *unused, double *out_7415837776820641915);
void car_H_25(double *state, double *unused, double *out_4330195312054247132);
void car_h_24(double *state, double *unused, double *out_3085904839322552657);
void car_H_24(double *state, double *unused, double *out_7915516081804143058);
void car_h_30(double *state, double *unused, double *out_7140643714536136026);
void car_H_30(double *state, double *unused, double *out_4459534259197487202);
void car_h_26(double *state, double *unused, double *out_6197133861634473591);
void car_H_26(double *state, double *unused, double *out_8071698630928303356);
void car_h_27(double *state, double *unused, double *out_2414164509159796270);
void car_H_27(double *state, double *unused, double *out_6634297570997912113);
void car_h_29(double *state, double *unused, double *out_2138970446875290381);
void car_H_29(double *state, double *unused, double *out_8347660297867463146);
void car_h_28(double *state, double *unused, double *out_4104612343895477230);
void car_H_28(double *state, double *unused, double *out_5016684758772557896);
void car_h_31(double *state, double *unused, double *out_5965206384191758748);
void car_H_31(double *state, double *unused, double *out_4299549350177286704);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}