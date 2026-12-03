#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3282907155992254369);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8007440566164598863);
void pose_H_mod_fun(double *state, double *out_6653561039186937468);
void pose_f_fun(double *state, double dt, double *out_7651126153720938308);
void pose_F_fun(double *state, double dt, double *out_7692481927695124218);
void pose_h_4(double *state, double *unused, double *out_5432669855650340103);
void pose_H_4(double *state, double *unused, double *out_8518960955731664895);
void pose_h_10(double *state, double *unused, double *out_6652263043467040843);
void pose_H_10(double *state, double *unused, double *out_7376277586348497689);
void pose_h_13(double *state, double *unused, double *out_315930245269025886);
void pose_H_13(double *state, double *unused, double *out_6715509292645553920);
void pose_h_14(double *state, double *unused, double *out_2063098399723881995);
void pose_H_14(double *state, double *unused, double *out_5964542261638402192);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}