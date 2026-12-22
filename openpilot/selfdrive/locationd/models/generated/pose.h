#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3734130651231054962);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5896459527286655184);
void pose_H_mod_fun(double *state, double *out_8637316936255376067);
void pose_f_fun(double *state, double dt, double *out_3701628627470130043);
void pose_F_fun(double *state, double dt, double *out_604671752671676864);
void pose_h_4(double *state, double *unused, double *out_5442340641748958788);
void pose_H_4(double *state, double *unused, double *out_388518691910432711);
void pose_h_10(double *state, double *unused, double *out_2479332079602463786);
void pose_H_10(double *state, double *unused, double *out_3723948342489337204);
void pose_h_13(double *state, double *unused, double *out_4298629881542418775);
void pose_H_13(double *state, double *unused, double *out_2823755133421900090);
void pose_h_14(double *state, double *unused, double *out_8004311434649776457);
void pose_H_14(double *state, double *unused, double *out_3574722164429051818);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}