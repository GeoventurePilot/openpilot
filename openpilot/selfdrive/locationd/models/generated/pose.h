#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8452390162825446619);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1485030758657907699);
void pose_H_mod_fun(double *state, double *out_7484872184995062485);
void pose_f_fun(double *state, double dt, double *out_3483512913210300020);
void pose_F_fun(double *state, double dt, double *out_4727185147399752053);
void pose_h_4(double *state, double *unused, double *out_399298462388533185);
void pose_H_4(double *state, double *unused, double *out_3713064975151154913);
void pose_h_10(double *state, double *unused, double *out_7689365428238261429);
void pose_H_10(double *state, double *unused, double *out_3316097641859222521);
void pose_h_13(double *state, double *unused, double *out_7784108968209813223);
void pose_H_13(double *state, double *unused, double *out_3897566233165546016);
void pose_h_14(double *state, double *unused, double *out_435153870755525577);
void pose_H_14(double *state, double *unused, double *out_6795853407446527209);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}