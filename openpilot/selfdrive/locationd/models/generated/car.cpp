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
void err_fun(double *nom_x, double *delta_x, double *out_7762549001525600101) {
   out_7762549001525600101[0] = delta_x[0] + nom_x[0];
   out_7762549001525600101[1] = delta_x[1] + nom_x[1];
   out_7762549001525600101[2] = delta_x[2] + nom_x[2];
   out_7762549001525600101[3] = delta_x[3] + nom_x[3];
   out_7762549001525600101[4] = delta_x[4] + nom_x[4];
   out_7762549001525600101[5] = delta_x[5] + nom_x[5];
   out_7762549001525600101[6] = delta_x[6] + nom_x[6];
   out_7762549001525600101[7] = delta_x[7] + nom_x[7];
   out_7762549001525600101[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3973380111575564514) {
   out_3973380111575564514[0] = -nom_x[0] + true_x[0];
   out_3973380111575564514[1] = -nom_x[1] + true_x[1];
   out_3973380111575564514[2] = -nom_x[2] + true_x[2];
   out_3973380111575564514[3] = -nom_x[3] + true_x[3];
   out_3973380111575564514[4] = -nom_x[4] + true_x[4];
   out_3973380111575564514[5] = -nom_x[5] + true_x[5];
   out_3973380111575564514[6] = -nom_x[6] + true_x[6];
   out_3973380111575564514[7] = -nom_x[7] + true_x[7];
   out_3973380111575564514[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1944676874879060618) {
   out_1944676874879060618[0] = 1.0;
   out_1944676874879060618[1] = 0.0;
   out_1944676874879060618[2] = 0.0;
   out_1944676874879060618[3] = 0.0;
   out_1944676874879060618[4] = 0.0;
   out_1944676874879060618[5] = 0.0;
   out_1944676874879060618[6] = 0.0;
   out_1944676874879060618[7] = 0.0;
   out_1944676874879060618[8] = 0.0;
   out_1944676874879060618[9] = 0.0;
   out_1944676874879060618[10] = 1.0;
   out_1944676874879060618[11] = 0.0;
   out_1944676874879060618[12] = 0.0;
   out_1944676874879060618[13] = 0.0;
   out_1944676874879060618[14] = 0.0;
   out_1944676874879060618[15] = 0.0;
   out_1944676874879060618[16] = 0.0;
   out_1944676874879060618[17] = 0.0;
   out_1944676874879060618[18] = 0.0;
   out_1944676874879060618[19] = 0.0;
   out_1944676874879060618[20] = 1.0;
   out_1944676874879060618[21] = 0.0;
   out_1944676874879060618[22] = 0.0;
   out_1944676874879060618[23] = 0.0;
   out_1944676874879060618[24] = 0.0;
   out_1944676874879060618[25] = 0.0;
   out_1944676874879060618[26] = 0.0;
   out_1944676874879060618[27] = 0.0;
   out_1944676874879060618[28] = 0.0;
   out_1944676874879060618[29] = 0.0;
   out_1944676874879060618[30] = 1.0;
   out_1944676874879060618[31] = 0.0;
   out_1944676874879060618[32] = 0.0;
   out_1944676874879060618[33] = 0.0;
   out_1944676874879060618[34] = 0.0;
   out_1944676874879060618[35] = 0.0;
   out_1944676874879060618[36] = 0.0;
   out_1944676874879060618[37] = 0.0;
   out_1944676874879060618[38] = 0.0;
   out_1944676874879060618[39] = 0.0;
   out_1944676874879060618[40] = 1.0;
   out_1944676874879060618[41] = 0.0;
   out_1944676874879060618[42] = 0.0;
   out_1944676874879060618[43] = 0.0;
   out_1944676874879060618[44] = 0.0;
   out_1944676874879060618[45] = 0.0;
   out_1944676874879060618[46] = 0.0;
   out_1944676874879060618[47] = 0.0;
   out_1944676874879060618[48] = 0.0;
   out_1944676874879060618[49] = 0.0;
   out_1944676874879060618[50] = 1.0;
   out_1944676874879060618[51] = 0.0;
   out_1944676874879060618[52] = 0.0;
   out_1944676874879060618[53] = 0.0;
   out_1944676874879060618[54] = 0.0;
   out_1944676874879060618[55] = 0.0;
   out_1944676874879060618[56] = 0.0;
   out_1944676874879060618[57] = 0.0;
   out_1944676874879060618[58] = 0.0;
   out_1944676874879060618[59] = 0.0;
   out_1944676874879060618[60] = 1.0;
   out_1944676874879060618[61] = 0.0;
   out_1944676874879060618[62] = 0.0;
   out_1944676874879060618[63] = 0.0;
   out_1944676874879060618[64] = 0.0;
   out_1944676874879060618[65] = 0.0;
   out_1944676874879060618[66] = 0.0;
   out_1944676874879060618[67] = 0.0;
   out_1944676874879060618[68] = 0.0;
   out_1944676874879060618[69] = 0.0;
   out_1944676874879060618[70] = 1.0;
   out_1944676874879060618[71] = 0.0;
   out_1944676874879060618[72] = 0.0;
   out_1944676874879060618[73] = 0.0;
   out_1944676874879060618[74] = 0.0;
   out_1944676874879060618[75] = 0.0;
   out_1944676874879060618[76] = 0.0;
   out_1944676874879060618[77] = 0.0;
   out_1944676874879060618[78] = 0.0;
   out_1944676874879060618[79] = 0.0;
   out_1944676874879060618[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8822741803258214482) {
   out_8822741803258214482[0] = state[0];
   out_8822741803258214482[1] = state[1];
   out_8822741803258214482[2] = state[2];
   out_8822741803258214482[3] = state[3];
   out_8822741803258214482[4] = state[4];
   out_8822741803258214482[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8822741803258214482[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8822741803258214482[7] = state[7];
   out_8822741803258214482[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4164824178409452139) {
   out_4164824178409452139[0] = 1;
   out_4164824178409452139[1] = 0;
   out_4164824178409452139[2] = 0;
   out_4164824178409452139[3] = 0;
   out_4164824178409452139[4] = 0;
   out_4164824178409452139[5] = 0;
   out_4164824178409452139[6] = 0;
   out_4164824178409452139[7] = 0;
   out_4164824178409452139[8] = 0;
   out_4164824178409452139[9] = 0;
   out_4164824178409452139[10] = 1;
   out_4164824178409452139[11] = 0;
   out_4164824178409452139[12] = 0;
   out_4164824178409452139[13] = 0;
   out_4164824178409452139[14] = 0;
   out_4164824178409452139[15] = 0;
   out_4164824178409452139[16] = 0;
   out_4164824178409452139[17] = 0;
   out_4164824178409452139[18] = 0;
   out_4164824178409452139[19] = 0;
   out_4164824178409452139[20] = 1;
   out_4164824178409452139[21] = 0;
   out_4164824178409452139[22] = 0;
   out_4164824178409452139[23] = 0;
   out_4164824178409452139[24] = 0;
   out_4164824178409452139[25] = 0;
   out_4164824178409452139[26] = 0;
   out_4164824178409452139[27] = 0;
   out_4164824178409452139[28] = 0;
   out_4164824178409452139[29] = 0;
   out_4164824178409452139[30] = 1;
   out_4164824178409452139[31] = 0;
   out_4164824178409452139[32] = 0;
   out_4164824178409452139[33] = 0;
   out_4164824178409452139[34] = 0;
   out_4164824178409452139[35] = 0;
   out_4164824178409452139[36] = 0;
   out_4164824178409452139[37] = 0;
   out_4164824178409452139[38] = 0;
   out_4164824178409452139[39] = 0;
   out_4164824178409452139[40] = 1;
   out_4164824178409452139[41] = 0;
   out_4164824178409452139[42] = 0;
   out_4164824178409452139[43] = 0;
   out_4164824178409452139[44] = 0;
   out_4164824178409452139[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4164824178409452139[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4164824178409452139[47] = -dt*stiffness_front*state[0]/state[1];
   out_4164824178409452139[48] = -dt*stiffness_front*state[0]/state[1];
   out_4164824178409452139[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4164824178409452139[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4164824178409452139[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4164824178409452139[52] = dt*stiffness_front*state[0]/state[1];
   out_4164824178409452139[53] = -9.8100000000000005*dt;
   out_4164824178409452139[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4164824178409452139[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4164824178409452139[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4164824178409452139[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4164824178409452139[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4164824178409452139[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4164824178409452139[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4164824178409452139[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4164824178409452139[62] = 0;
   out_4164824178409452139[63] = 0;
   out_4164824178409452139[64] = 0;
   out_4164824178409452139[65] = 0;
   out_4164824178409452139[66] = 0;
   out_4164824178409452139[67] = 0;
   out_4164824178409452139[68] = 0;
   out_4164824178409452139[69] = 0;
   out_4164824178409452139[70] = 1;
   out_4164824178409452139[71] = 0;
   out_4164824178409452139[72] = 0;
   out_4164824178409452139[73] = 0;
   out_4164824178409452139[74] = 0;
   out_4164824178409452139[75] = 0;
   out_4164824178409452139[76] = 0;
   out_4164824178409452139[77] = 0;
   out_4164824178409452139[78] = 0;
   out_4164824178409452139[79] = 0;
   out_4164824178409452139[80] = 1;
}
void h_25(double *state, double *unused, double *out_3976946419036393673) {
   out_3976946419036393673[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1578303775110431059) {
   out_1578303775110431059[0] = 0;
   out_1578303775110431059[1] = 0;
   out_1578303775110431059[2] = 0;
   out_1578303775110431059[3] = 0;
   out_1578303775110431059[4] = 0;
   out_1578303775110431059[5] = 0;
   out_1578303775110431059[6] = 1;
   out_1578303775110431059[7] = 0;
   out_1578303775110431059[8] = 0;
}
void h_24(double *state, double *unused, double *out_1130994262625792187) {
   out_1130994262625792187[0] = state[4];
   out_1130994262625792187[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7389689406133208024) {
   out_7389689406133208024[0] = 0;
   out_7389689406133208024[1] = 0;
   out_7389689406133208024[2] = 0;
   out_7389689406133208024[3] = 0;
   out_7389689406133208024[4] = 1;
   out_7389689406133208024[5] = 0;
   out_7389689406133208024[6] = 0;
   out_7389689406133208024[7] = 0;
   out_7389689406133208024[8] = 0;
   out_7389689406133208024[9] = 0;
   out_7389689406133208024[10] = 0;
   out_7389689406133208024[11] = 0;
   out_7389689406133208024[12] = 0;
   out_7389689406133208024[13] = 0;
   out_7389689406133208024[14] = 1;
   out_7389689406133208024[15] = 0;
   out_7389689406133208024[16] = 0;
   out_7389689406133208024[17] = 0;
}
void h_30(double *state, double *unused, double *out_8302683614702023640) {
   out_8302683614702023640[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2949392555017177139) {
   out_2949392555017177139[0] = 0;
   out_2949392555017177139[1] = 0;
   out_2949392555017177139[2] = 0;
   out_2949392555017177139[3] = 0;
   out_2949392555017177139[4] = 1;
   out_2949392555017177139[5] = 0;
   out_2949392555017177139[6] = 0;
   out_2949392555017177139[7] = 0;
   out_2949392555017177139[8] = 0;
}
void h_26(double *state, double *unused, double *out_2011304522016206824) {
   out_2011304522016206824[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2163199543763625165) {
   out_2163199543763625165[0] = 0;
   out_2163199543763625165[1] = 0;
   out_2163199543763625165[2] = 0;
   out_2163199543763625165[3] = 0;
   out_2163199543763625165[4] = 0;
   out_2163199543763625165[5] = 0;
   out_2163199543763625165[6] = 0;
   out_2163199543763625165[7] = 1;
   out_2163199543763625165[8] = 0;
}
void h_27(double *state, double *unused, double *out_1024726848624451972) {
   out_1024726848624451972[0] = state[3];
}
void H_27(double *state, double *unused, double *out_725798483833233922) {
   out_725798483833233922[0] = 0;
   out_725798483833233922[1] = 0;
   out_725798483833233922[2] = 0;
   out_725798483833233922[3] = 1;
   out_725798483833233922[4] = 0;
   out_725798483833233922[5] = 0;
   out_725798483833233922[6] = 0;
   out_725798483833233922[7] = 0;
   out_725798483833233922[8] = 0;
}
void h_29(double *state, double *unused, double *out_1299920910908957861) {
   out_1299920910908957861[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2439161210702784955) {
   out_2439161210702784955[0] = 0;
   out_2439161210702784955[1] = 1;
   out_2439161210702784955[2] = 0;
   out_2439161210702784955[3] = 0;
   out_2439161210702784955[4] = 0;
   out_2439161210702784955[5] = 0;
   out_2439161210702784955[6] = 0;
   out_2439161210702784955[7] = 0;
   out_2439161210702784955[8] = 0;
}
void h_28(double *state, double *unused, double *out_81216995722789537) {
   out_81216995722789537[0] = state[0];
}
void H_28(double *state, double *unused, double *out_475530939137458704) {
   out_475530939137458704[0] = 1;
   out_475530939137458704[1] = 0;
   out_475530939137458704[2] = 0;
   out_475530939137458704[3] = 0;
   out_475530939137458704[4] = 0;
   out_475530939137458704[5] = 0;
   out_475530939137458704[6] = 0;
   out_475530939137458704[7] = 0;
   out_475530939137458704[8] = 0;
}
void h_31(double *state, double *unused, double *out_7614395947290416023) {
   out_7614395947290416023[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1608949736987391487) {
   out_1608949736987391487[0] = 0;
   out_1608949736987391487[1] = 0;
   out_1608949736987391487[2] = 0;
   out_1608949736987391487[3] = 0;
   out_1608949736987391487[4] = 0;
   out_1608949736987391487[5] = 0;
   out_1608949736987391487[6] = 0;
   out_1608949736987391487[7] = 0;
   out_1608949736987391487[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7762549001525600101) {
  err_fun(nom_x, delta_x, out_7762549001525600101);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3973380111575564514) {
  inv_err_fun(nom_x, true_x, out_3973380111575564514);
}
void car_H_mod_fun(double *state, double *out_1944676874879060618) {
  H_mod_fun(state, out_1944676874879060618);
}
void car_f_fun(double *state, double dt, double *out_8822741803258214482) {
  f_fun(state,  dt, out_8822741803258214482);
}
void car_F_fun(double *state, double dt, double *out_4164824178409452139) {
  F_fun(state,  dt, out_4164824178409452139);
}
void car_h_25(double *state, double *unused, double *out_3976946419036393673) {
  h_25(state, unused, out_3976946419036393673);
}
void car_H_25(double *state, double *unused, double *out_1578303775110431059) {
  H_25(state, unused, out_1578303775110431059);
}
void car_h_24(double *state, double *unused, double *out_1130994262625792187) {
  h_24(state, unused, out_1130994262625792187);
}
void car_H_24(double *state, double *unused, double *out_7389689406133208024) {
  H_24(state, unused, out_7389689406133208024);
}
void car_h_30(double *state, double *unused, double *out_8302683614702023640) {
  h_30(state, unused, out_8302683614702023640);
}
void car_H_30(double *state, double *unused, double *out_2949392555017177139) {
  H_30(state, unused, out_2949392555017177139);
}
void car_h_26(double *state, double *unused, double *out_2011304522016206824) {
  h_26(state, unused, out_2011304522016206824);
}
void car_H_26(double *state, double *unused, double *out_2163199543763625165) {
  H_26(state, unused, out_2163199543763625165);
}
void car_h_27(double *state, double *unused, double *out_1024726848624451972) {
  h_27(state, unused, out_1024726848624451972);
}
void car_H_27(double *state, double *unused, double *out_725798483833233922) {
  H_27(state, unused, out_725798483833233922);
}
void car_h_29(double *state, double *unused, double *out_1299920910908957861) {
  h_29(state, unused, out_1299920910908957861);
}
void car_H_29(double *state, double *unused, double *out_2439161210702784955) {
  H_29(state, unused, out_2439161210702784955);
}
void car_h_28(double *state, double *unused, double *out_81216995722789537) {
  h_28(state, unused, out_81216995722789537);
}
void car_H_28(double *state, double *unused, double *out_475530939137458704) {
  H_28(state, unused, out_475530939137458704);
}
void car_h_31(double *state, double *unused, double *out_7614395947290416023) {
  h_31(state, unused, out_7614395947290416023);
}
void car_H_31(double *state, double *unused, double *out_1608949736987391487) {
  H_31(state, unused, out_1608949736987391487);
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
