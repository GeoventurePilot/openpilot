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
void err_fun(double *nom_x, double *delta_x, double *out_7203924914561238191) {
   out_7203924914561238191[0] = delta_x[0] + nom_x[0];
   out_7203924914561238191[1] = delta_x[1] + nom_x[1];
   out_7203924914561238191[2] = delta_x[2] + nom_x[2];
   out_7203924914561238191[3] = delta_x[3] + nom_x[3];
   out_7203924914561238191[4] = delta_x[4] + nom_x[4];
   out_7203924914561238191[5] = delta_x[5] + nom_x[5];
   out_7203924914561238191[6] = delta_x[6] + nom_x[6];
   out_7203924914561238191[7] = delta_x[7] + nom_x[7];
   out_7203924914561238191[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3478356880132374329) {
   out_3478356880132374329[0] = -nom_x[0] + true_x[0];
   out_3478356880132374329[1] = -nom_x[1] + true_x[1];
   out_3478356880132374329[2] = -nom_x[2] + true_x[2];
   out_3478356880132374329[3] = -nom_x[3] + true_x[3];
   out_3478356880132374329[4] = -nom_x[4] + true_x[4];
   out_3478356880132374329[5] = -nom_x[5] + true_x[5];
   out_3478356880132374329[6] = -nom_x[6] + true_x[6];
   out_3478356880132374329[7] = -nom_x[7] + true_x[7];
   out_3478356880132374329[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7879924857369668948) {
   out_7879924857369668948[0] = 1.0;
   out_7879924857369668948[1] = 0.0;
   out_7879924857369668948[2] = 0.0;
   out_7879924857369668948[3] = 0.0;
   out_7879924857369668948[4] = 0.0;
   out_7879924857369668948[5] = 0.0;
   out_7879924857369668948[6] = 0.0;
   out_7879924857369668948[7] = 0.0;
   out_7879924857369668948[8] = 0.0;
   out_7879924857369668948[9] = 0.0;
   out_7879924857369668948[10] = 1.0;
   out_7879924857369668948[11] = 0.0;
   out_7879924857369668948[12] = 0.0;
   out_7879924857369668948[13] = 0.0;
   out_7879924857369668948[14] = 0.0;
   out_7879924857369668948[15] = 0.0;
   out_7879924857369668948[16] = 0.0;
   out_7879924857369668948[17] = 0.0;
   out_7879924857369668948[18] = 0.0;
   out_7879924857369668948[19] = 0.0;
   out_7879924857369668948[20] = 1.0;
   out_7879924857369668948[21] = 0.0;
   out_7879924857369668948[22] = 0.0;
   out_7879924857369668948[23] = 0.0;
   out_7879924857369668948[24] = 0.0;
   out_7879924857369668948[25] = 0.0;
   out_7879924857369668948[26] = 0.0;
   out_7879924857369668948[27] = 0.0;
   out_7879924857369668948[28] = 0.0;
   out_7879924857369668948[29] = 0.0;
   out_7879924857369668948[30] = 1.0;
   out_7879924857369668948[31] = 0.0;
   out_7879924857369668948[32] = 0.0;
   out_7879924857369668948[33] = 0.0;
   out_7879924857369668948[34] = 0.0;
   out_7879924857369668948[35] = 0.0;
   out_7879924857369668948[36] = 0.0;
   out_7879924857369668948[37] = 0.0;
   out_7879924857369668948[38] = 0.0;
   out_7879924857369668948[39] = 0.0;
   out_7879924857369668948[40] = 1.0;
   out_7879924857369668948[41] = 0.0;
   out_7879924857369668948[42] = 0.0;
   out_7879924857369668948[43] = 0.0;
   out_7879924857369668948[44] = 0.0;
   out_7879924857369668948[45] = 0.0;
   out_7879924857369668948[46] = 0.0;
   out_7879924857369668948[47] = 0.0;
   out_7879924857369668948[48] = 0.0;
   out_7879924857369668948[49] = 0.0;
   out_7879924857369668948[50] = 1.0;
   out_7879924857369668948[51] = 0.0;
   out_7879924857369668948[52] = 0.0;
   out_7879924857369668948[53] = 0.0;
   out_7879924857369668948[54] = 0.0;
   out_7879924857369668948[55] = 0.0;
   out_7879924857369668948[56] = 0.0;
   out_7879924857369668948[57] = 0.0;
   out_7879924857369668948[58] = 0.0;
   out_7879924857369668948[59] = 0.0;
   out_7879924857369668948[60] = 1.0;
   out_7879924857369668948[61] = 0.0;
   out_7879924857369668948[62] = 0.0;
   out_7879924857369668948[63] = 0.0;
   out_7879924857369668948[64] = 0.0;
   out_7879924857369668948[65] = 0.0;
   out_7879924857369668948[66] = 0.0;
   out_7879924857369668948[67] = 0.0;
   out_7879924857369668948[68] = 0.0;
   out_7879924857369668948[69] = 0.0;
   out_7879924857369668948[70] = 1.0;
   out_7879924857369668948[71] = 0.0;
   out_7879924857369668948[72] = 0.0;
   out_7879924857369668948[73] = 0.0;
   out_7879924857369668948[74] = 0.0;
   out_7879924857369668948[75] = 0.0;
   out_7879924857369668948[76] = 0.0;
   out_7879924857369668948[77] = 0.0;
   out_7879924857369668948[78] = 0.0;
   out_7879924857369668948[79] = 0.0;
   out_7879924857369668948[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_781429326303469922) {
   out_781429326303469922[0] = state[0];
   out_781429326303469922[1] = state[1];
   out_781429326303469922[2] = state[2];
   out_781429326303469922[3] = state[3];
   out_781429326303469922[4] = state[4];
   out_781429326303469922[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_781429326303469922[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_781429326303469922[7] = state[7];
   out_781429326303469922[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6016593335754786005) {
   out_6016593335754786005[0] = 1;
   out_6016593335754786005[1] = 0;
   out_6016593335754786005[2] = 0;
   out_6016593335754786005[3] = 0;
   out_6016593335754786005[4] = 0;
   out_6016593335754786005[5] = 0;
   out_6016593335754786005[6] = 0;
   out_6016593335754786005[7] = 0;
   out_6016593335754786005[8] = 0;
   out_6016593335754786005[9] = 0;
   out_6016593335754786005[10] = 1;
   out_6016593335754786005[11] = 0;
   out_6016593335754786005[12] = 0;
   out_6016593335754786005[13] = 0;
   out_6016593335754786005[14] = 0;
   out_6016593335754786005[15] = 0;
   out_6016593335754786005[16] = 0;
   out_6016593335754786005[17] = 0;
   out_6016593335754786005[18] = 0;
   out_6016593335754786005[19] = 0;
   out_6016593335754786005[20] = 1;
   out_6016593335754786005[21] = 0;
   out_6016593335754786005[22] = 0;
   out_6016593335754786005[23] = 0;
   out_6016593335754786005[24] = 0;
   out_6016593335754786005[25] = 0;
   out_6016593335754786005[26] = 0;
   out_6016593335754786005[27] = 0;
   out_6016593335754786005[28] = 0;
   out_6016593335754786005[29] = 0;
   out_6016593335754786005[30] = 1;
   out_6016593335754786005[31] = 0;
   out_6016593335754786005[32] = 0;
   out_6016593335754786005[33] = 0;
   out_6016593335754786005[34] = 0;
   out_6016593335754786005[35] = 0;
   out_6016593335754786005[36] = 0;
   out_6016593335754786005[37] = 0;
   out_6016593335754786005[38] = 0;
   out_6016593335754786005[39] = 0;
   out_6016593335754786005[40] = 1;
   out_6016593335754786005[41] = 0;
   out_6016593335754786005[42] = 0;
   out_6016593335754786005[43] = 0;
   out_6016593335754786005[44] = 0;
   out_6016593335754786005[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6016593335754786005[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6016593335754786005[47] = -dt*stiffness_front*state[0]/state[1];
   out_6016593335754786005[48] = -dt*stiffness_front*state[0]/state[1];
   out_6016593335754786005[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6016593335754786005[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6016593335754786005[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6016593335754786005[52] = dt*stiffness_front*state[0]/state[1];
   out_6016593335754786005[53] = -9.8100000000000005*dt;
   out_6016593335754786005[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6016593335754786005[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6016593335754786005[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6016593335754786005[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6016593335754786005[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6016593335754786005[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6016593335754786005[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6016593335754786005[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6016593335754786005[62] = 0;
   out_6016593335754786005[63] = 0;
   out_6016593335754786005[64] = 0;
   out_6016593335754786005[65] = 0;
   out_6016593335754786005[66] = 0;
   out_6016593335754786005[67] = 0;
   out_6016593335754786005[68] = 0;
   out_6016593335754786005[69] = 0;
   out_6016593335754786005[70] = 1;
   out_6016593335754786005[71] = 0;
   out_6016593335754786005[72] = 0;
   out_6016593335754786005[73] = 0;
   out_6016593335754786005[74] = 0;
   out_6016593335754786005[75] = 0;
   out_6016593335754786005[76] = 0;
   out_6016593335754786005[77] = 0;
   out_6016593335754786005[78] = 0;
   out_6016593335754786005[79] = 0;
   out_6016593335754786005[80] = 1;
}
void h_25(double *state, double *unused, double *out_7409226513856488454) {
   out_7409226513856488454[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4069796256449852717) {
   out_4069796256449852717[0] = 0;
   out_4069796256449852717[1] = 0;
   out_4069796256449852717[2] = 0;
   out_4069796256449852717[3] = 0;
   out_4069796256449852717[4] = 0;
   out_4069796256449852717[5] = 0;
   out_4069796256449852717[6] = 1;
   out_4069796256449852717[7] = 0;
   out_4069796256449852717[8] = 0;
}
void h_24(double *state, double *unused, double *out_3793694745160072367) {
   out_3793694745160072367[0] = state[4];
   out_3793694745160072367[1] = state[5];
}
void H_24(double *state, double *unused, double *out_799018608577854135) {
   out_799018608577854135[0] = 0;
   out_799018608577854135[1] = 0;
   out_799018608577854135[2] = 0;
   out_799018608577854135[3] = 0;
   out_799018608577854135[4] = 1;
   out_799018608577854135[5] = 0;
   out_799018608577854135[6] = 0;
   out_799018608577854135[7] = 0;
   out_799018608577854135[8] = 0;
   out_799018608577854135[9] = 0;
   out_799018608577854135[10] = 0;
   out_799018608577854135[11] = 0;
   out_799018608577854135[12] = 0;
   out_799018608577854135[13] = 0;
   out_799018608577854135[14] = 1;
   out_799018608577854135[15] = 0;
   out_799018608577854135[16] = 0;
   out_799018608577854135[17] = 0;
}
void h_30(double *state, double *unused, double *out_5958595121227605287) {
   out_5958595121227605287[0] = state[4];
}
void H_30(double *state, double *unused, double *out_457900073677755481) {
   out_457900073677755481[0] = 0;
   out_457900073677755481[1] = 0;
   out_457900073677755481[2] = 0;
   out_457900073677755481[3] = 0;
   out_457900073677755481[4] = 1;
   out_457900073677755481[5] = 0;
   out_457900073677755481[6] = 0;
   out_457900073677755481[7] = 0;
   out_457900073677755481[8] = 0;
}
void h_26(double *state, double *unused, double *out_8157918176759859622) {
   out_8157918176759859622[0] = state[7];
}
void H_26(double *state, double *unused, double *out_328292937575796493) {
   out_328292937575796493[0] = 0;
   out_328292937575796493[1] = 0;
   out_328292937575796493[2] = 0;
   out_328292937575796493[3] = 0;
   out_328292937575796493[4] = 0;
   out_328292937575796493[5] = 0;
   out_328292937575796493[6] = 0;
   out_328292937575796493[7] = 1;
   out_328292937575796493[8] = 0;
}
void h_27(double *state, double *unused, double *out_5159232072294348074) {
   out_5159232072294348074[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2632663385478180392) {
   out_2632663385478180392[0] = 0;
   out_2632663385478180392[1] = 0;
   out_2632663385478180392[2] = 0;
   out_2632663385478180392[3] = 1;
   out_2632663385478180392[4] = 0;
   out_2632663385478180392[5] = 0;
   out_2632663385478180392[6] = 0;
   out_2632663385478180392[7] = 0;
   out_2632663385478180392[8] = 0;
}
void h_29(double *state, double *unused, double *out_7486475684821100684) {
   out_7486475684821100684[0] = state[1];
}
void H_29(double *state, double *unused, double *out_52331270636636703) {
   out_52331270636636703[0] = 0;
   out_52331270636636703[1] = 1;
   out_52331270636636703[2] = 0;
   out_52331270636636703[3] = 0;
   out_52331270636636703[4] = 0;
   out_52331270636636703[5] = 0;
   out_52331270636636703[6] = 0;
   out_52331270636636703[7] = 0;
   out_52331270636636703[8] = 0;
}
void h_28(double *state, double *unused, double *out_6076602515160982031) {
   out_6076602515160982031[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5030067746432893871) {
   out_5030067746432893871[0] = 1;
   out_5030067746432893871[1] = 0;
   out_5030067746432893871[2] = 0;
   out_5030067746432893871[3] = 0;
   out_5030067746432893871[4] = 0;
   out_5030067746432893871[5] = 0;
   out_5030067746432893871[6] = 0;
   out_5030067746432893871[7] = 0;
   out_5030067746432893871[8] = 0;
}
void h_31(double *state, double *unused, double *out_8010644671469852008) {
   out_8010644671469852008[0] = state[8];
}
void H_31(double *state, double *unused, double *out_297915164657554983) {
   out_297915164657554983[0] = 0;
   out_297915164657554983[1] = 0;
   out_297915164657554983[2] = 0;
   out_297915164657554983[3] = 0;
   out_297915164657554983[4] = 0;
   out_297915164657554983[5] = 0;
   out_297915164657554983[6] = 0;
   out_297915164657554983[7] = 0;
   out_297915164657554983[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7203924914561238191) {
  err_fun(nom_x, delta_x, out_7203924914561238191);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3478356880132374329) {
  inv_err_fun(nom_x, true_x, out_3478356880132374329);
}
void car_H_mod_fun(double *state, double *out_7879924857369668948) {
  H_mod_fun(state, out_7879924857369668948);
}
void car_f_fun(double *state, double dt, double *out_781429326303469922) {
  f_fun(state,  dt, out_781429326303469922);
}
void car_F_fun(double *state, double dt, double *out_6016593335754786005) {
  F_fun(state,  dt, out_6016593335754786005);
}
void car_h_25(double *state, double *unused, double *out_7409226513856488454) {
  h_25(state, unused, out_7409226513856488454);
}
void car_H_25(double *state, double *unused, double *out_4069796256449852717) {
  H_25(state, unused, out_4069796256449852717);
}
void car_h_24(double *state, double *unused, double *out_3793694745160072367) {
  h_24(state, unused, out_3793694745160072367);
}
void car_H_24(double *state, double *unused, double *out_799018608577854135) {
  H_24(state, unused, out_799018608577854135);
}
void car_h_30(double *state, double *unused, double *out_5958595121227605287) {
  h_30(state, unused, out_5958595121227605287);
}
void car_H_30(double *state, double *unused, double *out_457900073677755481) {
  H_30(state, unused, out_457900073677755481);
}
void car_h_26(double *state, double *unused, double *out_8157918176759859622) {
  h_26(state, unused, out_8157918176759859622);
}
void car_H_26(double *state, double *unused, double *out_328292937575796493) {
  H_26(state, unused, out_328292937575796493);
}
void car_h_27(double *state, double *unused, double *out_5159232072294348074) {
  h_27(state, unused, out_5159232072294348074);
}
void car_H_27(double *state, double *unused, double *out_2632663385478180392) {
  H_27(state, unused, out_2632663385478180392);
}
void car_h_29(double *state, double *unused, double *out_7486475684821100684) {
  h_29(state, unused, out_7486475684821100684);
}
void car_H_29(double *state, double *unused, double *out_52331270636636703) {
  H_29(state, unused, out_52331270636636703);
}
void car_h_28(double *state, double *unused, double *out_6076602515160982031) {
  h_28(state, unused, out_6076602515160982031);
}
void car_H_28(double *state, double *unused, double *out_5030067746432893871) {
  H_28(state, unused, out_5030067746432893871);
}
void car_h_31(double *state, double *unused, double *out_8010644671469852008) {
  h_31(state, unused, out_8010644671469852008);
}
void car_H_31(double *state, double *unused, double *out_297915164657554983) {
  H_31(state, unused, out_297915164657554983);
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
