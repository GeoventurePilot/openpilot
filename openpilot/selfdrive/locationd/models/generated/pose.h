#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_922193101067285530);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8425682793220300044);
void pose_H_mod_fun(double *state, double *out_2030103927602867870);
void pose_f_fun(double *state, double dt, double *out_6115286640722468499);
void pose_F_fun(double *state, double dt, double *out_1397735330290296704);
void pose_h_4(double *state, double *unused, double *out_8260322168641743613);
void pose_H_4(double *state, double *unused, double *out_3122414457436212865);
void pose_h_10(double *state, double *unused, double *out_4665443485724207746);
void pose_H_10(double *state, double *unused, double *out_6817868010481187953);
void pose_h_13(double *state, double *unused, double *out_7748198158199272986);
void pose_H_13(double *state, double *unused, double *out_6334688282768545666);
void pose_h_14(double *state, double *unused, double *out_4800014544602959970);
void pose_H_14(double *state, double *unused, double *out_7085655313775697394);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}