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
void car_err_fun(double *nom_x, double *delta_x, double *out_1764025114727852302);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_583544688056550683);
void car_H_mod_fun(double *state, double *out_7112405053770938683);
void car_f_fun(double *state, double dt, double *out_69681063220401539);
void car_F_fun(double *state, double dt, double *out_6562459379399603981);
void car_h_25(double *state, double *unused, double *out_6716509533088962209);
void car_H_25(double *state, double *unused, double *out_3589424403781447006);
void car_h_24(double *state, double *unused, double *out_3625714001064635913);
void car_H_24(double *state, double *unused, double *out_31498804979123870);
void car_h_30(double *state, double *unused, double *out_561062337248302080);
void car_H_30(double *state, double *unused, double *out_3327265937710169749);
void car_h_26(double *state, double *unused, double *out_814828246288995389);
void car_H_26(double *state, double *unused, double *out_7330927722655503230);
void car_h_27(double *state, double *unused, double *out_1714836265428116564);
void car_H_27(double *state, double *unused, double *out_1152502625909744838);
void car_h_29(double *state, double *unused, double *out_3165467658056999731);
void car_H_29(double *state, double *unused, double *out_3837497282024561933);
void car_h_28(double *state, double *unused, double *out_9149979699856817377);
void car_H_28(double *state, double *unused, double *out_1244901735044968641);
void car_h_31(double *state, double *unused, double *out_54325693261388727);
void car_H_31(double *state, double *unused, double *out_3558778441904486578);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}