#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_7108299511762898137);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6054511147019031134);
void car_H_mod_fun(double *state, double *out_6989165222101759196);
void car_f_fun(double *state, double dt, double *out_7497200661864076908);
void car_F_fun(double *state, double dt, double *out_8246819530969018064);
void car_h_25(double *state, double *unused, double *out_1333825719655563660);
void car_H_25(double *state, double *unused, double *out_7938286144130241405);
void car_h_24(double *state, double *unused, double *out_4023982426324662935);
void car_H_24(double *state, double *unused, double *out_3117964639474253142);
void car_h_30(double *state, double *unused, double *out_2527857756772937992);
void car_H_30(double *state, double *unused, double *out_7808947196987001335);
void car_h_26(double *state, double *unused, double *out_2698049459062386955);
void car_H_26(double *state, double *unused, double *out_4196782825256185181);
void car_h_27(double *state, double *unused, double *out_7384011200213128666);
void car_H_27(double *state, double *unused, double *out_5634183885186576424);
void car_h_29(double *state, double *unused, double *out_7529531024433783637);
void car_H_29(double *state, double *unused, double *out_8319178541301393519);
void car_h_28(double *state, double *unused, double *out_8734265066723624708);
void car_H_28(double *state, double *unused, double *out_3236779524231862945);
void car_h_31(double *state, double *unused, double *out_8301140884336596154);
void car_H_31(double *state, double *unused, double *out_7968932106007201833);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}