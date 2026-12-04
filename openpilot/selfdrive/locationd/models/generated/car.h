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
void car_err_fun(double *nom_x, double *delta_x, double *out_2198355231634639750);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3758715788337123948);
void car_H_mod_fun(double *state, double *out_4048756677267132309);
void car_f_fun(double *state, double dt, double *out_838810310818883168);
void car_F_fun(double *state, double dt, double *out_5124934251731775971);
void car_h_25(double *state, double *unused, double *out_8984936493131189097);
void car_H_25(double *state, double *unused, double *out_3872581355706727496);
void car_h_24(double *state, double *unused, double *out_6499364004137088668);
void car_H_24(double *state, double *unused, double *out_7430506954509050632);
void car_h_30(double *state, double *unused, double *out_821930103859820635);
void car_H_30(double *state, double *unused, double *out_6390914314213976123);
void car_h_26(double *state, double *unused, double *out_5103493945103481143);
void car_H_26(double *state, double *unused, double *out_131078036832671272);
void car_h_27(double *state, double *unused, double *out_3976723549237530064);
void car_H_27(double *state, double *unused, double *out_8614508385397919340);
void car_h_29(double *state, double *unused, double *out_6924449539593015025);
void car_H_29(double *state, double *unused, double *out_6901145658528368307);
void car_h_28(double *state, double *unused, double *out_7252571361984986653);
void car_H_28(double *state, double *unused, double *out_1818746641458837733);
void car_h_31(double *state, double *unused, double *out_1300143780707821470);
void car_H_31(double *state, double *unused, double *out_495130065400680204);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}