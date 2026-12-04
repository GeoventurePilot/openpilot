#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_342512457886391952);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7889067351301155348);
void pose_H_mod_fun(double *state, double *out_4540834082394384415);
void pose_f_fun(double *state, double dt, double *out_5838883875807084413);
void pose_F_fun(double *state, double dt, double *out_109845279864739526);
void pose_h_4(double *state, double *unused, double *out_7376796496379396405);
void pose_H_4(double *state, double *unused, double *out_5738781564277282519);
void pose_h_10(double *state, double *unused, double *out_6055011749097057420);
void pose_H_10(double *state, double *unused, double *out_577215189563252109);
void pose_h_13(double *state, double *unused, double *out_5427081213082996441);
void pose_H_13(double *state, double *unused, double *out_1905026100974758495);
void pose_h_14(double *state, double *unused, double *out_8789398688358496903);
void pose_H_14(double *state, double *unused, double *out_2655993131981910223);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}