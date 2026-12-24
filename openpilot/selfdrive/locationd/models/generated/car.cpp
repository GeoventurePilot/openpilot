#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3746878990916785739) {
   out_3746878990916785739[0] = delta_x[0] + nom_x[0];
   out_3746878990916785739[1] = delta_x[1] + nom_x[1];
   out_3746878990916785739[2] = delta_x[2] + nom_x[2];
   out_3746878990916785739[3] = delta_x[3] + nom_x[3];
   out_3746878990916785739[4] = delta_x[4] + nom_x[4];
   out_3746878990916785739[5] = delta_x[5] + nom_x[5];
   out_3746878990916785739[6] = delta_x[6] + nom_x[6];
   out_3746878990916785739[7] = delta_x[7] + nom_x[7];
   out_3746878990916785739[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8090486662620668206) {
   out_8090486662620668206[0] = -nom_x[0] + true_x[0];
   out_8090486662620668206[1] = -nom_x[1] + true_x[1];
   out_8090486662620668206[2] = -nom_x[2] + true_x[2];
   out_8090486662620668206[3] = -nom_x[3] + true_x[3];
   out_8090486662620668206[4] = -nom_x[4] + true_x[4];
   out_8090486662620668206[5] = -nom_x[5] + true_x[5];
   out_8090486662620668206[6] = -nom_x[6] + true_x[6];
   out_8090486662620668206[7] = -nom_x[7] + true_x[7];
   out_8090486662620668206[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6037431612228585884) {
   out_6037431612228585884[0] = 1.0;
   out_6037431612228585884[1] = 0.0;
   out_6037431612228585884[2] = 0.0;
   out_6037431612228585884[3] = 0.0;
   out_6037431612228585884[4] = 0.0;
   out_6037431612228585884[5] = 0.0;
   out_6037431612228585884[6] = 0.0;
   out_6037431612228585884[7] = 0.0;
   out_6037431612228585884[8] = 0.0;
   out_6037431612228585884[9] = 0.0;
   out_6037431612228585884[10] = 1.0;
   out_6037431612228585884[11] = 0.0;
   out_6037431612228585884[12] = 0.0;
   out_6037431612228585884[13] = 0.0;
   out_6037431612228585884[14] = 0.0;
   out_6037431612228585884[15] = 0.0;
   out_6037431612228585884[16] = 0.0;
   out_6037431612228585884[17] = 0.0;
   out_6037431612228585884[18] = 0.0;
   out_6037431612228585884[19] = 0.0;
   out_6037431612228585884[20] = 1.0;
   out_6037431612228585884[21] = 0.0;
   out_6037431612228585884[22] = 0.0;
   out_6037431612228585884[23] = 0.0;
   out_6037431612228585884[24] = 0.0;
   out_6037431612228585884[25] = 0.0;
   out_6037431612228585884[26] = 0.0;
   out_6037431612228585884[27] = 0.0;
   out_6037431612228585884[28] = 0.0;
   out_6037431612228585884[29] = 0.0;
   out_6037431612228585884[30] = 1.0;
   out_6037431612228585884[31] = 0.0;
   out_6037431612228585884[32] = 0.0;
   out_6037431612228585884[33] = 0.0;
   out_6037431612228585884[34] = 0.0;
   out_6037431612228585884[35] = 0.0;
   out_6037431612228585884[36] = 0.0;
   out_6037431612228585884[37] = 0.0;
   out_6037431612228585884[38] = 0.0;
   out_6037431612228585884[39] = 0.0;
   out_6037431612228585884[40] = 1.0;
   out_6037431612228585884[41] = 0.0;
   out_6037431612228585884[42] = 0.0;
   out_6037431612228585884[43] = 0.0;
   out_6037431612228585884[44] = 0.0;
   out_6037431612228585884[45] = 0.0;
   out_6037431612228585884[46] = 0.0;
   out_6037431612228585884[47] = 0.0;
   out_6037431612228585884[48] = 0.0;
   out_6037431612228585884[49] = 0.0;
   out_6037431612228585884[50] = 1.0;
   out_6037431612228585884[51] = 0.0;
   out_6037431612228585884[52] = 0.0;
   out_6037431612228585884[53] = 0.0;
   out_6037431612228585884[54] = 0.0;
   out_6037431612228585884[55] = 0.0;
   out_6037431612228585884[56] = 0.0;
   out_6037431612228585884[57] = 0.0;
   out_6037431612228585884[58] = 0.0;
   out_6037431612228585884[59] = 0.0;
   out_6037431612228585884[60] = 1.0;
   out_6037431612228585884[61] = 0.0;
   out_6037431612228585884[62] = 0.0;
   out_6037431612228585884[63] = 0.0;
   out_6037431612228585884[64] = 0.0;
   out_6037431612228585884[65] = 0.0;
   out_6037431612228585884[66] = 0.0;
   out_6037431612228585884[67] = 0.0;
   out_6037431612228585884[68] = 0.0;
   out_6037431612228585884[69] = 0.0;
   out_6037431612228585884[70] = 1.0;
   out_6037431612228585884[71] = 0.0;
   out_6037431612228585884[72] = 0.0;
   out_6037431612228585884[73] = 0.0;
   out_6037431612228585884[74] = 0.0;
   out_6037431612228585884[75] = 0.0;
   out_6037431612228585884[76] = 0.0;
   out_6037431612228585884[77] = 0.0;
   out_6037431612228585884[78] = 0.0;
   out_6037431612228585884[79] = 0.0;
   out_6037431612228585884[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_9076292542619268881) {
   out_9076292542619268881[0] = state[0];
   out_9076292542619268881[1] = state[1];
   out_9076292542619268881[2] = state[2];
   out_9076292542619268881[3] = state[3];
   out_9076292542619268881[4] = state[4];
   out_9076292542619268881[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_9076292542619268881[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_9076292542619268881[7] = state[7];
   out_9076292542619268881[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2795879171862204836) {
   out_2795879171862204836[0] = 1;
   out_2795879171862204836[1] = 0;
   out_2795879171862204836[2] = 0;
   out_2795879171862204836[3] = 0;
   out_2795879171862204836[4] = 0;
   out_2795879171862204836[5] = 0;
   out_2795879171862204836[6] = 0;
   out_2795879171862204836[7] = 0;
   out_2795879171862204836[8] = 0;
   out_2795879171862204836[9] = 0;
   out_2795879171862204836[10] = 1;
   out_2795879171862204836[11] = 0;
   out_2795879171862204836[12] = 0;
   out_2795879171862204836[13] = 0;
   out_2795879171862204836[14] = 0;
   out_2795879171862204836[15] = 0;
   out_2795879171862204836[16] = 0;
   out_2795879171862204836[17] = 0;
   out_2795879171862204836[18] = 0;
   out_2795879171862204836[19] = 0;
   out_2795879171862204836[20] = 1;
   out_2795879171862204836[21] = 0;
   out_2795879171862204836[22] = 0;
   out_2795879171862204836[23] = 0;
   out_2795879171862204836[24] = 0;
   out_2795879171862204836[25] = 0;
   out_2795879171862204836[26] = 0;
   out_2795879171862204836[27] = 0;
   out_2795879171862204836[28] = 0;
   out_2795879171862204836[29] = 0;
   out_2795879171862204836[30] = 1;
   out_2795879171862204836[31] = 0;
   out_2795879171862204836[32] = 0;
   out_2795879171862204836[33] = 0;
   out_2795879171862204836[34] = 0;
   out_2795879171862204836[35] = 0;
   out_2795879171862204836[36] = 0;
   out_2795879171862204836[37] = 0;
   out_2795879171862204836[38] = 0;
   out_2795879171862204836[39] = 0;
   out_2795879171862204836[40] = 1;
   out_2795879171862204836[41] = 0;
   out_2795879171862204836[42] = 0;
   out_2795879171862204836[43] = 0;
   out_2795879171862204836[44] = 0;
   out_2795879171862204836[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2795879171862204836[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2795879171862204836[47] = -dt*stiffness_front*state[0]/state[1];
   out_2795879171862204836[48] = -dt*stiffness_front*state[0]/state[1];
   out_2795879171862204836[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2795879171862204836[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2795879171862204836[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2795879171862204836[52] = dt*stiffness_front*state[0]/state[1];
   out_2795879171862204836[53] = -9.8100000000000005*dt;
   out_2795879171862204836[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2795879171862204836[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2795879171862204836[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2795879171862204836[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2795879171862204836[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2795879171862204836[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2795879171862204836[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2795879171862204836[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2795879171862204836[62] = 0;
   out_2795879171862204836[63] = 0;
   out_2795879171862204836[64] = 0;
   out_2795879171862204836[65] = 0;
   out_2795879171862204836[66] = 0;
   out_2795879171862204836[67] = 0;
   out_2795879171862204836[68] = 0;
   out_2795879171862204836[69] = 0;
   out_2795879171862204836[70] = 1;
   out_2795879171862204836[71] = 0;
   out_2795879171862204836[72] = 0;
   out_2795879171862204836[73] = 0;
   out_2795879171862204836[74] = 0;
   out_2795879171862204836[75] = 0;
   out_2795879171862204836[76] = 0;
   out_2795879171862204836[77] = 0;
   out_2795879171862204836[78] = 0;
   out_2795879171862204836[79] = 0;
   out_2795879171862204836[80] = 1;
}
void h_25(double *state, double *unused, double *out_4989955149624613409) {
   out_4989955149624613409[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7505620636296300892) {
   out_7505620636296300892[0] = 0;
   out_7505620636296300892[1] = 0;
   out_7505620636296300892[2] = 0;
   out_7505620636296300892[3] = 0;
   out_7505620636296300892[4] = 0;
   out_7505620636296300892[5] = 0;
   out_7505620636296300892[6] = 1;
   out_7505620636296300892[7] = 0;
   out_7505620636296300892[8] = 0;
}
void h_24(double *state, double *unused, double *out_4246088315710879739) {
   out_4246088315710879739[0] = state[4];
   out_4246088315710879739[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4740090757562089298) {
   out_4740090757562089298[0] = 0;
   out_4740090757562089298[1] = 0;
   out_4740090757562089298[2] = 0;
   out_4740090757562089298[3] = 0;
   out_4740090757562089298[4] = 1;
   out_4740090757562089298[5] = 0;
   out_4740090757562089298[6] = 0;
   out_4740090757562089298[7] = 0;
   out_4740090757562089298[8] = 0;
   out_4740090757562089298[9] = 0;
   out_4740090757562089298[10] = 0;
   out_4740090757562089298[11] = 0;
   out_4740090757562089298[12] = 0;
   out_4740090757562089298[13] = 0;
   out_4740090757562089298[14] = 1;
   out_4740090757562089298[15] = 0;
   out_4740090757562089298[16] = 0;
   out_4740090757562089298[17] = 0;
}
void h_30(double *state, double *unused, double *out_2891317501129435776) {
   out_2891317501129435776[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6413427107285642526) {
   out_6413427107285642526[0] = 0;
   out_6413427107285642526[1] = 0;
   out_6413427107285642526[2] = 0;
   out_6413427107285642526[3] = 0;
   out_6413427107285642526[4] = 1;
   out_6413427107285642526[5] = 0;
   out_6413427107285642526[6] = 0;
   out_6413427107285642526[7] = 0;
   out_6413427107285642526[8] = 0;
}
void h_26(double *state, double *unused, double *out_2110355766531409869) {
   out_2110355766531409869[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7199620118539194500) {
   out_7199620118539194500[0] = 0;
   out_7199620118539194500[1] = 0;
   out_7199620118539194500[2] = 0;
   out_7199620118539194500[3] = 0;
   out_7199620118539194500[4] = 0;
   out_7199620118539194500[5] = 0;
   out_7199620118539194500[6] = 0;
   out_7199620118539194500[7] = 1;
   out_7199620118539194500[8] = 0;
}
void h_27(double *state, double *unused, double *out_4386639264948135892) {
   out_4386639264948135892[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8637021178469585743) {
   out_8637021178469585743[0] = 0;
   out_8637021178469585743[1] = 0;
   out_8637021178469585743[2] = 0;
   out_8637021178469585743[3] = 1;
   out_8637021178469585743[4] = 0;
   out_8637021178469585743[5] = 0;
   out_8637021178469585743[6] = 0;
   out_8637021178469585743[7] = 0;
   out_8637021178469585743[8] = 0;
}
void h_29(double *state, double *unused, double *out_4543825933299265037) {
   out_4543825933299265037[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6923658451600034710) {
   out_6923658451600034710[0] = 0;
   out_6923658451600034710[1] = 1;
   out_6923658451600034710[2] = 0;
   out_6923658451600034710[3] = 0;
   out_6923658451600034710[4] = 0;
   out_6923658451600034710[5] = 0;
   out_6923658451600034710[6] = 0;
   out_6923658451600034710[7] = 0;
   out_6923658451600034710[8] = 0;
}
void h_28(double *state, double *unused, double *out_5330149117849798327) {
   out_5330149117849798327[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1841259434530504136) {
   out_1841259434530504136[0] = 1;
   out_1841259434530504136[1] = 0;
   out_1841259434530504136[2] = 0;
   out_1841259434530504136[3] = 0;
   out_1841259434530504136[4] = 0;
   out_1841259434530504136[5] = 0;
   out_1841259434530504136[6] = 0;
   out_1841259434530504136[7] = 0;
   out_1841259434530504136[8] = 0;
}
void h_31(double *state, double *unused, double *out_7937681139980098370) {
   out_7937681139980098370[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6573412016305843024) {
   out_6573412016305843024[0] = 0;
   out_6573412016305843024[1] = 0;
   out_6573412016305843024[2] = 0;
   out_6573412016305843024[3] = 0;
   out_6573412016305843024[4] = 0;
   out_6573412016305843024[5] = 0;
   out_6573412016305843024[6] = 0;
   out_6573412016305843024[7] = 0;
   out_6573412016305843024[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_3746878990916785739) {
  err_fun(nom_x, delta_x, out_3746878990916785739);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8090486662620668206) {
  inv_err_fun(nom_x, true_x, out_8090486662620668206);
}
void car_H_mod_fun(double *state, double *out_6037431612228585884) {
  H_mod_fun(state, out_6037431612228585884);
}
void car_f_fun(double *state, double dt, double *out_9076292542619268881) {
  f_fun(state,  dt, out_9076292542619268881);
}
void car_F_fun(double *state, double dt, double *out_2795879171862204836) {
  F_fun(state,  dt, out_2795879171862204836);
}
void car_h_25(double *state, double *unused, double *out_4989955149624613409) {
  h_25(state, unused, out_4989955149624613409);
}
void car_H_25(double *state, double *unused, double *out_7505620636296300892) {
  H_25(state, unused, out_7505620636296300892);
}
void car_h_24(double *state, double *unused, double *out_4246088315710879739) {
  h_24(state, unused, out_4246088315710879739);
}
void car_H_24(double *state, double *unused, double *out_4740090757562089298) {
  H_24(state, unused, out_4740090757562089298);
}
void car_h_30(double *state, double *unused, double *out_2891317501129435776) {
  h_30(state, unused, out_2891317501129435776);
}
void car_H_30(double *state, double *unused, double *out_6413427107285642526) {
  H_30(state, unused, out_6413427107285642526);
}
void car_h_26(double *state, double *unused, double *out_2110355766531409869) {
  h_26(state, unused, out_2110355766531409869);
}
void car_H_26(double *state, double *unused, double *out_7199620118539194500) {
  H_26(state, unused, out_7199620118539194500);
}
void car_h_27(double *state, double *unused, double *out_4386639264948135892) {
  h_27(state, unused, out_4386639264948135892);
}
void car_H_27(double *state, double *unused, double *out_8637021178469585743) {
  H_27(state, unused, out_8637021178469585743);
}
void car_h_29(double *state, double *unused, double *out_4543825933299265037) {
  h_29(state, unused, out_4543825933299265037);
}
void car_H_29(double *state, double *unused, double *out_6923658451600034710) {
  H_29(state, unused, out_6923658451600034710);
}
void car_h_28(double *state, double *unused, double *out_5330149117849798327) {
  h_28(state, unused, out_5330149117849798327);
}
void car_H_28(double *state, double *unused, double *out_1841259434530504136) {
  H_28(state, unused, out_1841259434530504136);
}
void car_h_31(double *state, double *unused, double *out_7937681139980098370) {
  h_31(state, unused, out_7937681139980098370);
}
void car_H_31(double *state, double *unused, double *out_6573412016305843024) {
  H_31(state, unused, out_6573412016305843024);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
