#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2634057862324421207);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2192589721163261507);
void pose_H_mod_fun(double *state, double *out_2177775225020230513);
void pose_f_fun(double *state, double dt, double *out_7657822498558343547);
void pose_F_fun(double *state, double dt, double *out_2822772815288713911);
void pose_h_4(double *state, double *unused, double *out_8451014163577385542);
void pose_H_4(double *state, double *unused, double *out_7330293610059311248);
void pose_h_10(double *state, double *unused, double *out_190577203956891098);
void pose_H_10(double *state, double *unused, double *out_2598599407932346485);
void pose_h_13(double *state, double *unused, double *out_2961705483555535117);
void pose_H_13(double *state, double *unused, double *out_7904176638317907567);
void pose_h_14(double *state, double *unused, double *out_8216742531417718875);
void pose_H_14(double *state, double *unused, double *out_4247505177763938952);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}