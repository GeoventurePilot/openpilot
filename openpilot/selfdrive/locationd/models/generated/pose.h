#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3195660494842332366);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9117695800507574051);
void pose_H_mod_fun(double *state, double *out_2512563961972213487);
void pose_f_fun(double *state, double dt, double *out_3966683792834956548);
void pose_F_fun(double *state, double dt, double *out_7240044888999870295);
void pose_h_4(double *state, double *unused, double *out_4545440222656485349);
void pose_H_4(double *state, double *unused, double *out_2591461062695148659);
void pose_h_10(double *state, double *unused, double *out_8787728479650501391);
void pose_H_10(double *state, double *unused, double *out_4729769667914844963);
void pose_h_13(double *state, double *unused, double *out_8519901571480423166);
void pose_H_13(double *state, double *unused, double *out_8244651802697702028);
void pose_h_14(double *state, double *unused, double *out_6148380739996014114);
void pose_H_14(double *state, double *unused, double *out_6554701919034633188);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}