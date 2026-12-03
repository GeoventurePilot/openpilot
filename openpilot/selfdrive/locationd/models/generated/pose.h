#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_512891280250969763);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1091641088243950928);
void pose_H_mod_fun(double *state, double *out_5001088794043345411);
void pose_f_fun(double *state, double dt, double *out_4226611858950467630);
void pose_F_fun(double *state, double dt, double *out_4996148115832221044);
void pose_h_4(double *state, double *unused, double *out_6816205684103790943);
void pose_H_4(double *state, double *unused, double *out_8293136894627125470);
void pose_h_10(double *state, double *unused, double *out_362703593356291702);
void pose_H_10(double *state, double *unused, double *out_1155939052963459326);
void pose_h_13(double *state, double *unused, double *out_329330036735086444);
void pose_H_13(double *state, double *unused, double *out_5080863069294792669);
void pose_h_14(double *state, double *unused, double *out_286615474515775714);
void pose_H_14(double *state, double *unused, double *out_4329896038287640941);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}