#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3627561810407203599);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4235840615069646352);
void pose_H_mod_fun(double *state, double *out_8436774249181341971);
void pose_f_fun(double *state, double dt, double *out_1635093949027599201);
void pose_F_fun(double *state, double dt, double *out_4807100352013608081);
void pose_h_4(double *state, double *unused, double *out_2132254572126792765);
void pose_H_4(double *state, double *unused, double *out_5162552170390392718);
void pose_h_10(double *state, double *unused, double *out_8535717548361904694);
void pose_H_10(double *state, double *unused, double *out_2100648125500419584);
void pose_h_13(double *state, double *unused, double *out_2882569950366107036);
void pose_H_13(double *state, double *unused, double *out_8374825995722725519);
void pose_h_14(double *state, double *unused, double *out_3639084296391654235);
void pose_H_14(double *state, double *unused, double *out_9125793026729877247);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}