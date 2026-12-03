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
void err_fun(double *nom_x, double *delta_x, double *out_860840830033571849) {
   out_860840830033571849[0] = delta_x[0] + nom_x[0];
   out_860840830033571849[1] = delta_x[1] + nom_x[1];
   out_860840830033571849[2] = delta_x[2] + nom_x[2];
   out_860840830033571849[3] = delta_x[3] + nom_x[3];
   out_860840830033571849[4] = delta_x[4] + nom_x[4];
   out_860840830033571849[5] = delta_x[5] + nom_x[5];
   out_860840830033571849[6] = delta_x[6] + nom_x[6];
   out_860840830033571849[7] = delta_x[7] + nom_x[7];
   out_860840830033571849[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1114505452939939719) {
   out_1114505452939939719[0] = -nom_x[0] + true_x[0];
   out_1114505452939939719[1] = -nom_x[1] + true_x[1];
   out_1114505452939939719[2] = -nom_x[2] + true_x[2];
   out_1114505452939939719[3] = -nom_x[3] + true_x[3];
   out_1114505452939939719[4] = -nom_x[4] + true_x[4];
   out_1114505452939939719[5] = -nom_x[5] + true_x[5];
   out_1114505452939939719[6] = -nom_x[6] + true_x[6];
   out_1114505452939939719[7] = -nom_x[7] + true_x[7];
   out_1114505452939939719[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1040915776554096843) {
   out_1040915776554096843[0] = 1.0;
   out_1040915776554096843[1] = 0.0;
   out_1040915776554096843[2] = 0.0;
   out_1040915776554096843[3] = 0.0;
   out_1040915776554096843[4] = 0.0;
   out_1040915776554096843[5] = 0.0;
   out_1040915776554096843[6] = 0.0;
   out_1040915776554096843[7] = 0.0;
   out_1040915776554096843[8] = 0.0;
   out_1040915776554096843[9] = 0.0;
   out_1040915776554096843[10] = 1.0;
   out_1040915776554096843[11] = 0.0;
   out_1040915776554096843[12] = 0.0;
   out_1040915776554096843[13] = 0.0;
   out_1040915776554096843[14] = 0.0;
   out_1040915776554096843[15] = 0.0;
   out_1040915776554096843[16] = 0.0;
   out_1040915776554096843[17] = 0.0;
   out_1040915776554096843[18] = 0.0;
   out_1040915776554096843[19] = 0.0;
   out_1040915776554096843[20] = 1.0;
   out_1040915776554096843[21] = 0.0;
   out_1040915776554096843[22] = 0.0;
   out_1040915776554096843[23] = 0.0;
   out_1040915776554096843[24] = 0.0;
   out_1040915776554096843[25] = 0.0;
   out_1040915776554096843[26] = 0.0;
   out_1040915776554096843[27] = 0.0;
   out_1040915776554096843[28] = 0.0;
   out_1040915776554096843[29] = 0.0;
   out_1040915776554096843[30] = 1.0;
   out_1040915776554096843[31] = 0.0;
   out_1040915776554096843[32] = 0.0;
   out_1040915776554096843[33] = 0.0;
   out_1040915776554096843[34] = 0.0;
   out_1040915776554096843[35] = 0.0;
   out_1040915776554096843[36] = 0.0;
   out_1040915776554096843[37] = 0.0;
   out_1040915776554096843[38] = 0.0;
   out_1040915776554096843[39] = 0.0;
   out_1040915776554096843[40] = 1.0;
   out_1040915776554096843[41] = 0.0;
   out_1040915776554096843[42] = 0.0;
   out_1040915776554096843[43] = 0.0;
   out_1040915776554096843[44] = 0.0;
   out_1040915776554096843[45] = 0.0;
   out_1040915776554096843[46] = 0.0;
   out_1040915776554096843[47] = 0.0;
   out_1040915776554096843[48] = 0.0;
   out_1040915776554096843[49] = 0.0;
   out_1040915776554096843[50] = 1.0;
   out_1040915776554096843[51] = 0.0;
   out_1040915776554096843[52] = 0.0;
   out_1040915776554096843[53] = 0.0;
   out_1040915776554096843[54] = 0.0;
   out_1040915776554096843[55] = 0.0;
   out_1040915776554096843[56] = 0.0;
   out_1040915776554096843[57] = 0.0;
   out_1040915776554096843[58] = 0.0;
   out_1040915776554096843[59] = 0.0;
   out_1040915776554096843[60] = 1.0;
   out_1040915776554096843[61] = 0.0;
   out_1040915776554096843[62] = 0.0;
   out_1040915776554096843[63] = 0.0;
   out_1040915776554096843[64] = 0.0;
   out_1040915776554096843[65] = 0.0;
   out_1040915776554096843[66] = 0.0;
   out_1040915776554096843[67] = 0.0;
   out_1040915776554096843[68] = 0.0;
   out_1040915776554096843[69] = 0.0;
   out_1040915776554096843[70] = 1.0;
   out_1040915776554096843[71] = 0.0;
   out_1040915776554096843[72] = 0.0;
   out_1040915776554096843[73] = 0.0;
   out_1040915776554096843[74] = 0.0;
   out_1040915776554096843[75] = 0.0;
   out_1040915776554096843[76] = 0.0;
   out_1040915776554096843[77] = 0.0;
   out_1040915776554096843[78] = 0.0;
   out_1040915776554096843[79] = 0.0;
   out_1040915776554096843[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8715310443956322634) {
   out_8715310443956322634[0] = state[0];
   out_8715310443956322634[1] = state[1];
   out_8715310443956322634[2] = state[2];
   out_8715310443956322634[3] = state[3];
   out_8715310443956322634[4] = state[4];
   out_8715310443956322634[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8715310443956322634[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8715310443956322634[7] = state[7];
   out_8715310443956322634[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7981134568918220523) {
   out_7981134568918220523[0] = 1;
   out_7981134568918220523[1] = 0;
   out_7981134568918220523[2] = 0;
   out_7981134568918220523[3] = 0;
   out_7981134568918220523[4] = 0;
   out_7981134568918220523[5] = 0;
   out_7981134568918220523[6] = 0;
   out_7981134568918220523[7] = 0;
   out_7981134568918220523[8] = 0;
   out_7981134568918220523[9] = 0;
   out_7981134568918220523[10] = 1;
   out_7981134568918220523[11] = 0;
   out_7981134568918220523[12] = 0;
   out_7981134568918220523[13] = 0;
   out_7981134568918220523[14] = 0;
   out_7981134568918220523[15] = 0;
   out_7981134568918220523[16] = 0;
   out_7981134568918220523[17] = 0;
   out_7981134568918220523[18] = 0;
   out_7981134568918220523[19] = 0;
   out_7981134568918220523[20] = 1;
   out_7981134568918220523[21] = 0;
   out_7981134568918220523[22] = 0;
   out_7981134568918220523[23] = 0;
   out_7981134568918220523[24] = 0;
   out_7981134568918220523[25] = 0;
   out_7981134568918220523[26] = 0;
   out_7981134568918220523[27] = 0;
   out_7981134568918220523[28] = 0;
   out_7981134568918220523[29] = 0;
   out_7981134568918220523[30] = 1;
   out_7981134568918220523[31] = 0;
   out_7981134568918220523[32] = 0;
   out_7981134568918220523[33] = 0;
   out_7981134568918220523[34] = 0;
   out_7981134568918220523[35] = 0;
   out_7981134568918220523[36] = 0;
   out_7981134568918220523[37] = 0;
   out_7981134568918220523[38] = 0;
   out_7981134568918220523[39] = 0;
   out_7981134568918220523[40] = 1;
   out_7981134568918220523[41] = 0;
   out_7981134568918220523[42] = 0;
   out_7981134568918220523[43] = 0;
   out_7981134568918220523[44] = 0;
   out_7981134568918220523[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7981134568918220523[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7981134568918220523[47] = -dt*stiffness_front*state[0]/state[1];
   out_7981134568918220523[48] = -dt*stiffness_front*state[0]/state[1];
   out_7981134568918220523[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7981134568918220523[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7981134568918220523[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7981134568918220523[52] = dt*stiffness_front*state[0]/state[1];
   out_7981134568918220523[53] = -9.8100000000000005*dt;
   out_7981134568918220523[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7981134568918220523[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7981134568918220523[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7981134568918220523[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7981134568918220523[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7981134568918220523[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7981134568918220523[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7981134568918220523[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7981134568918220523[62] = 0;
   out_7981134568918220523[63] = 0;
   out_7981134568918220523[64] = 0;
   out_7981134568918220523[65] = 0;
   out_7981134568918220523[66] = 0;
   out_7981134568918220523[67] = 0;
   out_7981134568918220523[68] = 0;
   out_7981134568918220523[69] = 0;
   out_7981134568918220523[70] = 1;
   out_7981134568918220523[71] = 0;
   out_7981134568918220523[72] = 0;
   out_7981134568918220523[73] = 0;
   out_7981134568918220523[74] = 0;
   out_7981134568918220523[75] = 0;
   out_7981134568918220523[76] = 0;
   out_7981134568918220523[77] = 0;
   out_7981134568918220523[78] = 0;
   out_7981134568918220523[79] = 0;
   out_7981134568918220523[80] = 1;
}
void h_25(double *state, double *unused, double *out_2084653878947005957) {
   out_2084653878947005957[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8152272449358140394) {
   out_8152272449358140394[0] = 0;
   out_8152272449358140394[1] = 0;
   out_8152272449358140394[2] = 0;
   out_8152272449358140394[3] = 0;
   out_8152272449358140394[4] = 0;
   out_8152272449358140394[5] = 0;
   out_8152272449358140394[6] = 1;
   out_8152272449358140394[7] = 0;
   out_8152272449358140394[8] = 0;
}
void h_24(double *state, double *unused, double *out_4387485734713325319) {
   out_4387485734713325319[0] = state[4];
   out_4387485734713325319[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8121822025345911656) {
   out_8121822025345911656[0] = 0;
   out_8121822025345911656[1] = 0;
   out_8121822025345911656[2] = 0;
   out_8121822025345911656[3] = 0;
   out_8121822025345911656[4] = 1;
   out_8121822025345911656[5] = 0;
   out_8121822025345911656[6] = 0;
   out_8121822025345911656[7] = 0;
   out_8121822025345911656[8] = 0;
   out_8121822025345911656[9] = 0;
   out_8121822025345911656[10] = 0;
   out_8121822025345911656[11] = 0;
   out_8121822025345911656[12] = 0;
   out_8121822025345911656[13] = 0;
   out_8121822025345911656[14] = 1;
   out_8121822025345911656[15] = 0;
   out_8121822025345911656[16] = 0;
   out_8121822025345911656[17] = 0;
}
void h_30(double *state, double *unused, double *out_1777029597481495695) {
   out_1777029597481495695[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5766775294223803024) {
   out_5766775294223803024[0] = 0;
   out_5766775294223803024[1] = 0;
   out_5766775294223803024[2] = 0;
   out_5766775294223803024[3] = 0;
   out_5766775294223803024[4] = 1;
   out_5766775294223803024[5] = 0;
   out_5766775294223803024[6] = 0;
   out_5766775294223803024[7] = 0;
   out_5766775294223803024[8] = 0;
}
void h_26(double *state, double *unused, double *out_6811133084323345713) {
   out_6811133084323345713[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6552968305477354998) {
   out_6552968305477354998[0] = 0;
   out_6552968305477354998[1] = 0;
   out_6552968305477354998[2] = 0;
   out_6552968305477354998[3] = 0;
   out_6552968305477354998[4] = 0;
   out_6552968305477354998[5] = 0;
   out_6552968305477354998[6] = 0;
   out_6552968305477354998[7] = 1;
   out_6552968305477354998[8] = 0;
}
void h_27(double *state, double *unused, double *out_3782309940308430180) {
   out_3782309940308430180[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7990369365407746241) {
   out_7990369365407746241[0] = 0;
   out_7990369365407746241[1] = 0;
   out_7990369365407746241[2] = 0;
   out_7990369365407746241[3] = 1;
   out_7990369365407746241[4] = 0;
   out_7990369365407746241[5] = 0;
   out_7990369365407746241[6] = 0;
   out_7990369365407746241[7] = 0;
   out_7990369365407746241[8] = 0;
}
void h_29(double *state, double *unused, double *out_4622011919932353451) {
   out_4622011919932353451[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6277006638538195208) {
   out_6277006638538195208[0] = 0;
   out_6277006638538195208[1] = 1;
   out_6277006638538195208[2] = 0;
   out_6277006638538195208[3] = 0;
   out_6277006638538195208[4] = 0;
   out_6277006638538195208[5] = 0;
   out_6277006638538195208[6] = 0;
   out_6277006638538195208[7] = 0;
   out_6277006638538195208[8] = 0;
}
void h_28(double *state, double *unused, double *out_601592267137118417) {
   out_601592267137118417[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8240636910103521459) {
   out_8240636910103521459[0] = 1;
   out_8240636910103521459[1] = 0;
   out_8240636910103521459[2] = 0;
   out_8240636910103521459[3] = 0;
   out_8240636910103521459[4] = 0;
   out_8240636910103521459[5] = 0;
   out_8240636910103521459[6] = 0;
   out_8240636910103521459[7] = 0;
   out_8240636910103521459[8] = 0;
}
void h_31(double *state, double *unused, double *out_2005939754993181626) {
   out_2005939754993181626[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8121626487481179966) {
   out_8121626487481179966[0] = 0;
   out_8121626487481179966[1] = 0;
   out_8121626487481179966[2] = 0;
   out_8121626487481179966[3] = 0;
   out_8121626487481179966[4] = 0;
   out_8121626487481179966[5] = 0;
   out_8121626487481179966[6] = 0;
   out_8121626487481179966[7] = 0;
   out_8121626487481179966[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_860840830033571849) {
  err_fun(nom_x, delta_x, out_860840830033571849);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1114505452939939719) {
  inv_err_fun(nom_x, true_x, out_1114505452939939719);
}
void car_H_mod_fun(double *state, double *out_1040915776554096843) {
  H_mod_fun(state, out_1040915776554096843);
}
void car_f_fun(double *state, double dt, double *out_8715310443956322634) {
  f_fun(state,  dt, out_8715310443956322634);
}
void car_F_fun(double *state, double dt, double *out_7981134568918220523) {
  F_fun(state,  dt, out_7981134568918220523);
}
void car_h_25(double *state, double *unused, double *out_2084653878947005957) {
  h_25(state, unused, out_2084653878947005957);
}
void car_H_25(double *state, double *unused, double *out_8152272449358140394) {
  H_25(state, unused, out_8152272449358140394);
}
void car_h_24(double *state, double *unused, double *out_4387485734713325319) {
  h_24(state, unused, out_4387485734713325319);
}
void car_H_24(double *state, double *unused, double *out_8121822025345911656) {
  H_24(state, unused, out_8121822025345911656);
}
void car_h_30(double *state, double *unused, double *out_1777029597481495695) {
  h_30(state, unused, out_1777029597481495695);
}
void car_H_30(double *state, double *unused, double *out_5766775294223803024) {
  H_30(state, unused, out_5766775294223803024);
}
void car_h_26(double *state, double *unused, double *out_6811133084323345713) {
  h_26(state, unused, out_6811133084323345713);
}
void car_H_26(double *state, double *unused, double *out_6552968305477354998) {
  H_26(state, unused, out_6552968305477354998);
}
void car_h_27(double *state, double *unused, double *out_3782309940308430180) {
  h_27(state, unused, out_3782309940308430180);
}
void car_H_27(double *state, double *unused, double *out_7990369365407746241) {
  H_27(state, unused, out_7990369365407746241);
}
void car_h_29(double *state, double *unused, double *out_4622011919932353451) {
  h_29(state, unused, out_4622011919932353451);
}
void car_H_29(double *state, double *unused, double *out_6277006638538195208) {
  H_29(state, unused, out_6277006638538195208);
}
void car_h_28(double *state, double *unused, double *out_601592267137118417) {
  h_28(state, unused, out_601592267137118417);
}
void car_H_28(double *state, double *unused, double *out_8240636910103521459) {
  H_28(state, unused, out_8240636910103521459);
}
void car_h_31(double *state, double *unused, double *out_2005939754993181626) {
  h_31(state, unused, out_2005939754993181626);
}
void car_H_31(double *state, double *unused, double *out_8121626487481179966) {
  H_31(state, unused, out_8121626487481179966);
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
