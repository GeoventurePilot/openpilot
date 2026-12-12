#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4879993572104015613);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5769934291367571204);
void pose_H_mod_fun(double *state, double *out_970324675541707578);
void pose_f_fun(double *state, double dt, double *out_3520796240295051634);
void pose_F_fun(double *state, double dt, double *out_1118093956191105124);
void pose_h_4(double *state, double *unused, double *out_8937678577139345675);
void pose_H_4(double *state, double *unused, double *out_7278473568803235778);
void pose_h_10(double *state, double *unused, double *out_1582723877764079468);
void pose_H_10(double *state, double *unused, double *out_6035275034576510673);
void pose_h_13(double *state, double *unused, double *out_6175439981896590559);
void pose_H_13(double *state, double *unused, double *out_7955996679573983037);
void pose_h_14(double *state, double *unused, double *out_7647296818654008667);
void pose_H_14(double *state, double *unused, double *out_7205029648566831309);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}