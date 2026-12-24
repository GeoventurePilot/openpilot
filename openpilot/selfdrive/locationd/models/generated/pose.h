#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3542186203632260269);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9162936054341778322);
void pose_H_mod_fun(double *state, double *out_5724702598188012018);
void pose_f_fun(double *state, double dt, double *out_7072873377769558676);
void pose_F_fun(double *state, double dt, double *out_1280124944592567176);
void pose_h_4(double *state, double *unused, double *out_5661946498659896711);
void pose_H_4(double *state, double *unused, double *out_6922650080070910122);
void pose_h_10(double *state, double *unused, double *out_6590105294353728380);
void pose_H_10(double *state, double *unused, double *out_1724870573356851132);
void pose_h_13(double *state, double *unused, double *out_4666596178089195677);
void pose_H_13(double *state, double *unused, double *out_8311820168306308693);
void pose_h_14(double *state, double *unused, double *out_3111019106651838527);
void pose_H_14(double *state, double *unused, double *out_7560853137299156965);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}