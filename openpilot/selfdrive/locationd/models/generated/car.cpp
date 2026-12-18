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
void err_fun(double *nom_x, double *delta_x, double *out_7108299511762898137) {
   out_7108299511762898137[0] = delta_x[0] + nom_x[0];
   out_7108299511762898137[1] = delta_x[1] + nom_x[1];
   out_7108299511762898137[2] = delta_x[2] + nom_x[2];
   out_7108299511762898137[3] = delta_x[3] + nom_x[3];
   out_7108299511762898137[4] = delta_x[4] + nom_x[4];
   out_7108299511762898137[5] = delta_x[5] + nom_x[5];
   out_7108299511762898137[6] = delta_x[6] + nom_x[6];
   out_7108299511762898137[7] = delta_x[7] + nom_x[7];
   out_7108299511762898137[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6054511147019031134) {
   out_6054511147019031134[0] = -nom_x[0] + true_x[0];
   out_6054511147019031134[1] = -nom_x[1] + true_x[1];
   out_6054511147019031134[2] = -nom_x[2] + true_x[2];
   out_6054511147019031134[3] = -nom_x[3] + true_x[3];
   out_6054511147019031134[4] = -nom_x[4] + true_x[4];
   out_6054511147019031134[5] = -nom_x[5] + true_x[5];
   out_6054511147019031134[6] = -nom_x[6] + true_x[6];
   out_6054511147019031134[7] = -nom_x[7] + true_x[7];
   out_6054511147019031134[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6989165222101759196) {
   out_6989165222101759196[0] = 1.0;
   out_6989165222101759196[1] = 0.0;
   out_6989165222101759196[2] = 0.0;
   out_6989165222101759196[3] = 0.0;
   out_6989165222101759196[4] = 0.0;
   out_6989165222101759196[5] = 0.0;
   out_6989165222101759196[6] = 0.0;
   out_6989165222101759196[7] = 0.0;
   out_6989165222101759196[8] = 0.0;
   out_6989165222101759196[9] = 0.0;
   out_6989165222101759196[10] = 1.0;
   out_6989165222101759196[11] = 0.0;
   out_6989165222101759196[12] = 0.0;
   out_6989165222101759196[13] = 0.0;
   out_6989165222101759196[14] = 0.0;
   out_6989165222101759196[15] = 0.0;
   out_6989165222101759196[16] = 0.0;
   out_6989165222101759196[17] = 0.0;
   out_6989165222101759196[18] = 0.0;
   out_6989165222101759196[19] = 0.0;
   out_6989165222101759196[20] = 1.0;
   out_6989165222101759196[21] = 0.0;
   out_6989165222101759196[22] = 0.0;
   out_6989165222101759196[23] = 0.0;
   out_6989165222101759196[24] = 0.0;
   out_6989165222101759196[25] = 0.0;
   out_6989165222101759196[26] = 0.0;
   out_6989165222101759196[27] = 0.0;
   out_6989165222101759196[28] = 0.0;
   out_6989165222101759196[29] = 0.0;
   out_6989165222101759196[30] = 1.0;
   out_6989165222101759196[31] = 0.0;
   out_6989165222101759196[32] = 0.0;
   out_6989165222101759196[33] = 0.0;
   out_6989165222101759196[34] = 0.0;
   out_6989165222101759196[35] = 0.0;
   out_6989165222101759196[36] = 0.0;
   out_6989165222101759196[37] = 0.0;
   out_6989165222101759196[38] = 0.0;
   out_6989165222101759196[39] = 0.0;
   out_6989165222101759196[40] = 1.0;
   out_6989165222101759196[41] = 0.0;
   out_6989165222101759196[42] = 0.0;
   out_6989165222101759196[43] = 0.0;
   out_6989165222101759196[44] = 0.0;
   out_6989165222101759196[45] = 0.0;
   out_6989165222101759196[46] = 0.0;
   out_6989165222101759196[47] = 0.0;
   out_6989165222101759196[48] = 0.0;
   out_6989165222101759196[49] = 0.0;
   out_6989165222101759196[50] = 1.0;
   out_6989165222101759196[51] = 0.0;
   out_6989165222101759196[52] = 0.0;
   out_6989165222101759196[53] = 0.0;
   out_6989165222101759196[54] = 0.0;
   out_6989165222101759196[55] = 0.0;
   out_6989165222101759196[56] = 0.0;
   out_6989165222101759196[57] = 0.0;
   out_6989165222101759196[58] = 0.0;
   out_6989165222101759196[59] = 0.0;
   out_6989165222101759196[60] = 1.0;
   out_6989165222101759196[61] = 0.0;
   out_6989165222101759196[62] = 0.0;
   out_6989165222101759196[63] = 0.0;
   out_6989165222101759196[64] = 0.0;
   out_6989165222101759196[65] = 0.0;
   out_6989165222101759196[66] = 0.0;
   out_6989165222101759196[67] = 0.0;
   out_6989165222101759196[68] = 0.0;
   out_6989165222101759196[69] = 0.0;
   out_6989165222101759196[70] = 1.0;
   out_6989165222101759196[71] = 0.0;
   out_6989165222101759196[72] = 0.0;
   out_6989165222101759196[73] = 0.0;
   out_6989165222101759196[74] = 0.0;
   out_6989165222101759196[75] = 0.0;
   out_6989165222101759196[76] = 0.0;
   out_6989165222101759196[77] = 0.0;
   out_6989165222101759196[78] = 0.0;
   out_6989165222101759196[79] = 0.0;
   out_6989165222101759196[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7497200661864076908) {
   out_7497200661864076908[0] = state[0];
   out_7497200661864076908[1] = state[1];
   out_7497200661864076908[2] = state[2];
   out_7497200661864076908[3] = state[3];
   out_7497200661864076908[4] = state[4];
   out_7497200661864076908[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7497200661864076908[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7497200661864076908[7] = state[7];
   out_7497200661864076908[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8246819530969018064) {
   out_8246819530969018064[0] = 1;
   out_8246819530969018064[1] = 0;
   out_8246819530969018064[2] = 0;
   out_8246819530969018064[3] = 0;
   out_8246819530969018064[4] = 0;
   out_8246819530969018064[5] = 0;
   out_8246819530969018064[6] = 0;
   out_8246819530969018064[7] = 0;
   out_8246819530969018064[8] = 0;
   out_8246819530969018064[9] = 0;
   out_8246819530969018064[10] = 1;
   out_8246819530969018064[11] = 0;
   out_8246819530969018064[12] = 0;
   out_8246819530969018064[13] = 0;
   out_8246819530969018064[14] = 0;
   out_8246819530969018064[15] = 0;
   out_8246819530969018064[16] = 0;
   out_8246819530969018064[17] = 0;
   out_8246819530969018064[18] = 0;
   out_8246819530969018064[19] = 0;
   out_8246819530969018064[20] = 1;
   out_8246819530969018064[21] = 0;
   out_8246819530969018064[22] = 0;
   out_8246819530969018064[23] = 0;
   out_8246819530969018064[24] = 0;
   out_8246819530969018064[25] = 0;
   out_8246819530969018064[26] = 0;
   out_8246819530969018064[27] = 0;
   out_8246819530969018064[28] = 0;
   out_8246819530969018064[29] = 0;
   out_8246819530969018064[30] = 1;
   out_8246819530969018064[31] = 0;
   out_8246819530969018064[32] = 0;
   out_8246819530969018064[33] = 0;
   out_8246819530969018064[34] = 0;
   out_8246819530969018064[35] = 0;
   out_8246819530969018064[36] = 0;
   out_8246819530969018064[37] = 0;
   out_8246819530969018064[38] = 0;
   out_8246819530969018064[39] = 0;
   out_8246819530969018064[40] = 1;
   out_8246819530969018064[41] = 0;
   out_8246819530969018064[42] = 0;
   out_8246819530969018064[43] = 0;
   out_8246819530969018064[44] = 0;
   out_8246819530969018064[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8246819530969018064[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8246819530969018064[47] = -dt*stiffness_front*state[0]/state[1];
   out_8246819530969018064[48] = -dt*stiffness_front*state[0]/state[1];
   out_8246819530969018064[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8246819530969018064[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8246819530969018064[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8246819530969018064[52] = dt*stiffness_front*state[0]/state[1];
   out_8246819530969018064[53] = -9.8100000000000005*dt;
   out_8246819530969018064[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8246819530969018064[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8246819530969018064[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8246819530969018064[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8246819530969018064[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8246819530969018064[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8246819530969018064[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8246819530969018064[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8246819530969018064[62] = 0;
   out_8246819530969018064[63] = 0;
   out_8246819530969018064[64] = 0;
   out_8246819530969018064[65] = 0;
   out_8246819530969018064[66] = 0;
   out_8246819530969018064[67] = 0;
   out_8246819530969018064[68] = 0;
   out_8246819530969018064[69] = 0;
   out_8246819530969018064[70] = 1;
   out_8246819530969018064[71] = 0;
   out_8246819530969018064[72] = 0;
   out_8246819530969018064[73] = 0;
   out_8246819530969018064[74] = 0;
   out_8246819530969018064[75] = 0;
   out_8246819530969018064[76] = 0;
   out_8246819530969018064[77] = 0;
   out_8246819530969018064[78] = 0;
   out_8246819530969018064[79] = 0;
   out_8246819530969018064[80] = 1;
}
void h_25(double *state, double *unused, double *out_1333825719655563660) {
   out_1333825719655563660[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7938286144130241405) {
   out_7938286144130241405[0] = 0;
   out_7938286144130241405[1] = 0;
   out_7938286144130241405[2] = 0;
   out_7938286144130241405[3] = 0;
   out_7938286144130241405[4] = 0;
   out_7938286144130241405[5] = 0;
   out_7938286144130241405[6] = 1;
   out_7938286144130241405[7] = 0;
   out_7938286144130241405[8] = 0;
}
void h_24(double *state, double *unused, double *out_4023982426324662935) {
   out_4023982426324662935[0] = state[4];
   out_4023982426324662935[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3117964639474253142) {
   out_3117964639474253142[0] = 0;
   out_3117964639474253142[1] = 0;
   out_3117964639474253142[2] = 0;
   out_3117964639474253142[3] = 0;
   out_3117964639474253142[4] = 1;
   out_3117964639474253142[5] = 0;
   out_3117964639474253142[6] = 0;
   out_3117964639474253142[7] = 0;
   out_3117964639474253142[8] = 0;
   out_3117964639474253142[9] = 0;
   out_3117964639474253142[10] = 0;
   out_3117964639474253142[11] = 0;
   out_3117964639474253142[12] = 0;
   out_3117964639474253142[13] = 0;
   out_3117964639474253142[14] = 1;
   out_3117964639474253142[15] = 0;
   out_3117964639474253142[16] = 0;
   out_3117964639474253142[17] = 0;
}
void h_30(double *state, double *unused, double *out_2527857756772937992) {
   out_2527857756772937992[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7808947196987001335) {
   out_7808947196987001335[0] = 0;
   out_7808947196987001335[1] = 0;
   out_7808947196987001335[2] = 0;
   out_7808947196987001335[3] = 0;
   out_7808947196987001335[4] = 1;
   out_7808947196987001335[5] = 0;
   out_7808947196987001335[6] = 0;
   out_7808947196987001335[7] = 0;
   out_7808947196987001335[8] = 0;
}
void h_26(double *state, double *unused, double *out_2698049459062386955) {
   out_2698049459062386955[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4196782825256185181) {
   out_4196782825256185181[0] = 0;
   out_4196782825256185181[1] = 0;
   out_4196782825256185181[2] = 0;
   out_4196782825256185181[3] = 0;
   out_4196782825256185181[4] = 0;
   out_4196782825256185181[5] = 0;
   out_4196782825256185181[6] = 0;
   out_4196782825256185181[7] = 1;
   out_4196782825256185181[8] = 0;
}
void h_27(double *state, double *unused, double *out_7384011200213128666) {
   out_7384011200213128666[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5634183885186576424) {
   out_5634183885186576424[0] = 0;
   out_5634183885186576424[1] = 0;
   out_5634183885186576424[2] = 0;
   out_5634183885186576424[3] = 1;
   out_5634183885186576424[4] = 0;
   out_5634183885186576424[5] = 0;
   out_5634183885186576424[6] = 0;
   out_5634183885186576424[7] = 0;
   out_5634183885186576424[8] = 0;
}
void h_29(double *state, double *unused, double *out_7529531024433783637) {
   out_7529531024433783637[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8319178541301393519) {
   out_8319178541301393519[0] = 0;
   out_8319178541301393519[1] = 1;
   out_8319178541301393519[2] = 0;
   out_8319178541301393519[3] = 0;
   out_8319178541301393519[4] = 0;
   out_8319178541301393519[5] = 0;
   out_8319178541301393519[6] = 0;
   out_8319178541301393519[7] = 0;
   out_8319178541301393519[8] = 0;
}
void h_28(double *state, double *unused, double *out_8734265066723624708) {
   out_8734265066723624708[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3236779524231862945) {
   out_3236779524231862945[0] = 1;
   out_3236779524231862945[1] = 0;
   out_3236779524231862945[2] = 0;
   out_3236779524231862945[3] = 0;
   out_3236779524231862945[4] = 0;
   out_3236779524231862945[5] = 0;
   out_3236779524231862945[6] = 0;
   out_3236779524231862945[7] = 0;
   out_3236779524231862945[8] = 0;
}
void h_31(double *state, double *unused, double *out_8301140884336596154) {
   out_8301140884336596154[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7968932106007201833) {
   out_7968932106007201833[0] = 0;
   out_7968932106007201833[1] = 0;
   out_7968932106007201833[2] = 0;
   out_7968932106007201833[3] = 0;
   out_7968932106007201833[4] = 0;
   out_7968932106007201833[5] = 0;
   out_7968932106007201833[6] = 0;
   out_7968932106007201833[7] = 0;
   out_7968932106007201833[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7108299511762898137) {
  err_fun(nom_x, delta_x, out_7108299511762898137);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6054511147019031134) {
  inv_err_fun(nom_x, true_x, out_6054511147019031134);
}
void car_H_mod_fun(double *state, double *out_6989165222101759196) {
  H_mod_fun(state, out_6989165222101759196);
}
void car_f_fun(double *state, double dt, double *out_7497200661864076908) {
  f_fun(state,  dt, out_7497200661864076908);
}
void car_F_fun(double *state, double dt, double *out_8246819530969018064) {
  F_fun(state,  dt, out_8246819530969018064);
}
void car_h_25(double *state, double *unused, double *out_1333825719655563660) {
  h_25(state, unused, out_1333825719655563660);
}
void car_H_25(double *state, double *unused, double *out_7938286144130241405) {
  H_25(state, unused, out_7938286144130241405);
}
void car_h_24(double *state, double *unused, double *out_4023982426324662935) {
  h_24(state, unused, out_4023982426324662935);
}
void car_H_24(double *state, double *unused, double *out_3117964639474253142) {
  H_24(state, unused, out_3117964639474253142);
}
void car_h_30(double *state, double *unused, double *out_2527857756772937992) {
  h_30(state, unused, out_2527857756772937992);
}
void car_H_30(double *state, double *unused, double *out_7808947196987001335) {
  H_30(state, unused, out_7808947196987001335);
}
void car_h_26(double *state, double *unused, double *out_2698049459062386955) {
  h_26(state, unused, out_2698049459062386955);
}
void car_H_26(double *state, double *unused, double *out_4196782825256185181) {
  H_26(state, unused, out_4196782825256185181);
}
void car_h_27(double *state, double *unused, double *out_7384011200213128666) {
  h_27(state, unused, out_7384011200213128666);
}
void car_H_27(double *state, double *unused, double *out_5634183885186576424) {
  H_27(state, unused, out_5634183885186576424);
}
void car_h_29(double *state, double *unused, double *out_7529531024433783637) {
  h_29(state, unused, out_7529531024433783637);
}
void car_H_29(double *state, double *unused, double *out_8319178541301393519) {
  H_29(state, unused, out_8319178541301393519);
}
void car_h_28(double *state, double *unused, double *out_8734265066723624708) {
  h_28(state, unused, out_8734265066723624708);
}
void car_H_28(double *state, double *unused, double *out_3236779524231862945) {
  H_28(state, unused, out_3236779524231862945);
}
void car_h_31(double *state, double *unused, double *out_8301140884336596154) {
  h_31(state, unused, out_8301140884336596154);
}
void car_H_31(double *state, double *unused, double *out_7968932106007201833) {
  H_31(state, unused, out_7968932106007201833);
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
