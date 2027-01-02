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
void err_fun(double *nom_x, double *delta_x, double *out_7642632548479684918) {
   out_7642632548479684918[0] = delta_x[0] + nom_x[0];
   out_7642632548479684918[1] = delta_x[1] + nom_x[1];
   out_7642632548479684918[2] = delta_x[2] + nom_x[2];
   out_7642632548479684918[3] = delta_x[3] + nom_x[3];
   out_7642632548479684918[4] = delta_x[4] + nom_x[4];
   out_7642632548479684918[5] = delta_x[5] + nom_x[5];
   out_7642632548479684918[6] = delta_x[6] + nom_x[6];
   out_7642632548479684918[7] = delta_x[7] + nom_x[7];
   out_7642632548479684918[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3751050802728153800) {
   out_3751050802728153800[0] = -nom_x[0] + true_x[0];
   out_3751050802728153800[1] = -nom_x[1] + true_x[1];
   out_3751050802728153800[2] = -nom_x[2] + true_x[2];
   out_3751050802728153800[3] = -nom_x[3] + true_x[3];
   out_3751050802728153800[4] = -nom_x[4] + true_x[4];
   out_3751050802728153800[5] = -nom_x[5] + true_x[5];
   out_3751050802728153800[6] = -nom_x[6] + true_x[6];
   out_3751050802728153800[7] = -nom_x[7] + true_x[7];
   out_3751050802728153800[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2261670026293534376) {
   out_2261670026293534376[0] = 1.0;
   out_2261670026293534376[1] = 0.0;
   out_2261670026293534376[2] = 0.0;
   out_2261670026293534376[3] = 0.0;
   out_2261670026293534376[4] = 0.0;
   out_2261670026293534376[5] = 0.0;
   out_2261670026293534376[6] = 0.0;
   out_2261670026293534376[7] = 0.0;
   out_2261670026293534376[8] = 0.0;
   out_2261670026293534376[9] = 0.0;
   out_2261670026293534376[10] = 1.0;
   out_2261670026293534376[11] = 0.0;
   out_2261670026293534376[12] = 0.0;
   out_2261670026293534376[13] = 0.0;
   out_2261670026293534376[14] = 0.0;
   out_2261670026293534376[15] = 0.0;
   out_2261670026293534376[16] = 0.0;
   out_2261670026293534376[17] = 0.0;
   out_2261670026293534376[18] = 0.0;
   out_2261670026293534376[19] = 0.0;
   out_2261670026293534376[20] = 1.0;
   out_2261670026293534376[21] = 0.0;
   out_2261670026293534376[22] = 0.0;
   out_2261670026293534376[23] = 0.0;
   out_2261670026293534376[24] = 0.0;
   out_2261670026293534376[25] = 0.0;
   out_2261670026293534376[26] = 0.0;
   out_2261670026293534376[27] = 0.0;
   out_2261670026293534376[28] = 0.0;
   out_2261670026293534376[29] = 0.0;
   out_2261670026293534376[30] = 1.0;
   out_2261670026293534376[31] = 0.0;
   out_2261670026293534376[32] = 0.0;
   out_2261670026293534376[33] = 0.0;
   out_2261670026293534376[34] = 0.0;
   out_2261670026293534376[35] = 0.0;
   out_2261670026293534376[36] = 0.0;
   out_2261670026293534376[37] = 0.0;
   out_2261670026293534376[38] = 0.0;
   out_2261670026293534376[39] = 0.0;
   out_2261670026293534376[40] = 1.0;
   out_2261670026293534376[41] = 0.0;
   out_2261670026293534376[42] = 0.0;
   out_2261670026293534376[43] = 0.0;
   out_2261670026293534376[44] = 0.0;
   out_2261670026293534376[45] = 0.0;
   out_2261670026293534376[46] = 0.0;
   out_2261670026293534376[47] = 0.0;
   out_2261670026293534376[48] = 0.0;
   out_2261670026293534376[49] = 0.0;
   out_2261670026293534376[50] = 1.0;
   out_2261670026293534376[51] = 0.0;
   out_2261670026293534376[52] = 0.0;
   out_2261670026293534376[53] = 0.0;
   out_2261670026293534376[54] = 0.0;
   out_2261670026293534376[55] = 0.0;
   out_2261670026293534376[56] = 0.0;
   out_2261670026293534376[57] = 0.0;
   out_2261670026293534376[58] = 0.0;
   out_2261670026293534376[59] = 0.0;
   out_2261670026293534376[60] = 1.0;
   out_2261670026293534376[61] = 0.0;
   out_2261670026293534376[62] = 0.0;
   out_2261670026293534376[63] = 0.0;
   out_2261670026293534376[64] = 0.0;
   out_2261670026293534376[65] = 0.0;
   out_2261670026293534376[66] = 0.0;
   out_2261670026293534376[67] = 0.0;
   out_2261670026293534376[68] = 0.0;
   out_2261670026293534376[69] = 0.0;
   out_2261670026293534376[70] = 1.0;
   out_2261670026293534376[71] = 0.0;
   out_2261670026293534376[72] = 0.0;
   out_2261670026293534376[73] = 0.0;
   out_2261670026293534376[74] = 0.0;
   out_2261670026293534376[75] = 0.0;
   out_2261670026293534376[76] = 0.0;
   out_2261670026293534376[77] = 0.0;
   out_2261670026293534376[78] = 0.0;
   out_2261670026293534376[79] = 0.0;
   out_2261670026293534376[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6818977347337400098) {
   out_6818977347337400098[0] = state[0];
   out_6818977347337400098[1] = state[1];
   out_6818977347337400098[2] = state[2];
   out_6818977347337400098[3] = state[3];
   out_6818977347337400098[4] = state[4];
   out_6818977347337400098[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6818977347337400098[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6818977347337400098[7] = state[7];
   out_6818977347337400098[8] = state[8];
}
void F_fun(double *state, double dt, double *out_761944255460908558) {
   out_761944255460908558[0] = 1;
   out_761944255460908558[1] = 0;
   out_761944255460908558[2] = 0;
   out_761944255460908558[3] = 0;
   out_761944255460908558[4] = 0;
   out_761944255460908558[5] = 0;
   out_761944255460908558[6] = 0;
   out_761944255460908558[7] = 0;
   out_761944255460908558[8] = 0;
   out_761944255460908558[9] = 0;
   out_761944255460908558[10] = 1;
   out_761944255460908558[11] = 0;
   out_761944255460908558[12] = 0;
   out_761944255460908558[13] = 0;
   out_761944255460908558[14] = 0;
   out_761944255460908558[15] = 0;
   out_761944255460908558[16] = 0;
   out_761944255460908558[17] = 0;
   out_761944255460908558[18] = 0;
   out_761944255460908558[19] = 0;
   out_761944255460908558[20] = 1;
   out_761944255460908558[21] = 0;
   out_761944255460908558[22] = 0;
   out_761944255460908558[23] = 0;
   out_761944255460908558[24] = 0;
   out_761944255460908558[25] = 0;
   out_761944255460908558[26] = 0;
   out_761944255460908558[27] = 0;
   out_761944255460908558[28] = 0;
   out_761944255460908558[29] = 0;
   out_761944255460908558[30] = 1;
   out_761944255460908558[31] = 0;
   out_761944255460908558[32] = 0;
   out_761944255460908558[33] = 0;
   out_761944255460908558[34] = 0;
   out_761944255460908558[35] = 0;
   out_761944255460908558[36] = 0;
   out_761944255460908558[37] = 0;
   out_761944255460908558[38] = 0;
   out_761944255460908558[39] = 0;
   out_761944255460908558[40] = 1;
   out_761944255460908558[41] = 0;
   out_761944255460908558[42] = 0;
   out_761944255460908558[43] = 0;
   out_761944255460908558[44] = 0;
   out_761944255460908558[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_761944255460908558[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_761944255460908558[47] = -dt*stiffness_front*state[0]/state[1];
   out_761944255460908558[48] = -dt*stiffness_front*state[0]/state[1];
   out_761944255460908558[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_761944255460908558[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_761944255460908558[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_761944255460908558[52] = dt*stiffness_front*state[0]/state[1];
   out_761944255460908558[53] = -9.8100000000000005*dt;
   out_761944255460908558[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_761944255460908558[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_761944255460908558[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_761944255460908558[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_761944255460908558[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_761944255460908558[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_761944255460908558[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_761944255460908558[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_761944255460908558[62] = 0;
   out_761944255460908558[63] = 0;
   out_761944255460908558[64] = 0;
   out_761944255460908558[65] = 0;
   out_761944255460908558[66] = 0;
   out_761944255460908558[67] = 0;
   out_761944255460908558[68] = 0;
   out_761944255460908558[69] = 0;
   out_761944255460908558[70] = 1;
   out_761944255460908558[71] = 0;
   out_761944255460908558[72] = 0;
   out_761944255460908558[73] = 0;
   out_761944255460908558[74] = 0;
   out_761944255460908558[75] = 0;
   out_761944255460908558[76] = 0;
   out_761944255460908558[77] = 0;
   out_761944255460908558[78] = 0;
   out_761944255460908558[79] = 0;
   out_761944255460908558[80] = 1;
}
void h_25(double *state, double *unused, double *out_7415837776820641915) {
   out_7415837776820641915[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4330195312054247132) {
   out_4330195312054247132[0] = 0;
   out_4330195312054247132[1] = 0;
   out_4330195312054247132[2] = 0;
   out_4330195312054247132[3] = 0;
   out_4330195312054247132[4] = 0;
   out_4330195312054247132[5] = 0;
   out_4330195312054247132[6] = 1;
   out_4330195312054247132[7] = 0;
   out_4330195312054247132[8] = 0;
}
void h_24(double *state, double *unused, double *out_3085904839322552657) {
   out_3085904839322552657[0] = state[4];
   out_3085904839322552657[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7915516081804143058) {
   out_7915516081804143058[0] = 0;
   out_7915516081804143058[1] = 0;
   out_7915516081804143058[2] = 0;
   out_7915516081804143058[3] = 0;
   out_7915516081804143058[4] = 1;
   out_7915516081804143058[5] = 0;
   out_7915516081804143058[6] = 0;
   out_7915516081804143058[7] = 0;
   out_7915516081804143058[8] = 0;
   out_7915516081804143058[9] = 0;
   out_7915516081804143058[10] = 0;
   out_7915516081804143058[11] = 0;
   out_7915516081804143058[12] = 0;
   out_7915516081804143058[13] = 0;
   out_7915516081804143058[14] = 1;
   out_7915516081804143058[15] = 0;
   out_7915516081804143058[16] = 0;
   out_7915516081804143058[17] = 0;
}
void h_30(double *state, double *unused, double *out_7140643714536136026) {
   out_7140643714536136026[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4459534259197487202) {
   out_4459534259197487202[0] = 0;
   out_4459534259197487202[1] = 0;
   out_4459534259197487202[2] = 0;
   out_4459534259197487202[3] = 0;
   out_4459534259197487202[4] = 1;
   out_4459534259197487202[5] = 0;
   out_4459534259197487202[6] = 0;
   out_4459534259197487202[7] = 0;
   out_4459534259197487202[8] = 0;
}
void h_26(double *state, double *unused, double *out_6197133861634473591) {
   out_6197133861634473591[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8071698630928303356) {
   out_8071698630928303356[0] = 0;
   out_8071698630928303356[1] = 0;
   out_8071698630928303356[2] = 0;
   out_8071698630928303356[3] = 0;
   out_8071698630928303356[4] = 0;
   out_8071698630928303356[5] = 0;
   out_8071698630928303356[6] = 0;
   out_8071698630928303356[7] = 1;
   out_8071698630928303356[8] = 0;
}
void h_27(double *state, double *unused, double *out_2414164509159796270) {
   out_2414164509159796270[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6634297570997912113) {
   out_6634297570997912113[0] = 0;
   out_6634297570997912113[1] = 0;
   out_6634297570997912113[2] = 0;
   out_6634297570997912113[3] = 1;
   out_6634297570997912113[4] = 0;
   out_6634297570997912113[5] = 0;
   out_6634297570997912113[6] = 0;
   out_6634297570997912113[7] = 0;
   out_6634297570997912113[8] = 0;
}
void h_29(double *state, double *unused, double *out_2138970446875290381) {
   out_2138970446875290381[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8347660297867463146) {
   out_8347660297867463146[0] = 0;
   out_8347660297867463146[1] = 1;
   out_8347660297867463146[2] = 0;
   out_8347660297867463146[3] = 0;
   out_8347660297867463146[4] = 0;
   out_8347660297867463146[5] = 0;
   out_8347660297867463146[6] = 0;
   out_8347660297867463146[7] = 0;
   out_8347660297867463146[8] = 0;
}
void h_28(double *state, double *unused, double *out_4104612343895477230) {
   out_4104612343895477230[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5016684758772557896) {
   out_5016684758772557896[0] = 1;
   out_5016684758772557896[1] = 0;
   out_5016684758772557896[2] = 0;
   out_5016684758772557896[3] = 0;
   out_5016684758772557896[4] = 0;
   out_5016684758772557896[5] = 0;
   out_5016684758772557896[6] = 0;
   out_5016684758772557896[7] = 0;
   out_5016684758772557896[8] = 0;
}
void h_31(double *state, double *unused, double *out_5965206384191758748) {
   out_5965206384191758748[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4299549350177286704) {
   out_4299549350177286704[0] = 0;
   out_4299549350177286704[1] = 0;
   out_4299549350177286704[2] = 0;
   out_4299549350177286704[3] = 0;
   out_4299549350177286704[4] = 0;
   out_4299549350177286704[5] = 0;
   out_4299549350177286704[6] = 0;
   out_4299549350177286704[7] = 0;
   out_4299549350177286704[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7642632548479684918) {
  err_fun(nom_x, delta_x, out_7642632548479684918);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3751050802728153800) {
  inv_err_fun(nom_x, true_x, out_3751050802728153800);
}
void car_H_mod_fun(double *state, double *out_2261670026293534376) {
  H_mod_fun(state, out_2261670026293534376);
}
void car_f_fun(double *state, double dt, double *out_6818977347337400098) {
  f_fun(state,  dt, out_6818977347337400098);
}
void car_F_fun(double *state, double dt, double *out_761944255460908558) {
  F_fun(state,  dt, out_761944255460908558);
}
void car_h_25(double *state, double *unused, double *out_7415837776820641915) {
  h_25(state, unused, out_7415837776820641915);
}
void car_H_25(double *state, double *unused, double *out_4330195312054247132) {
  H_25(state, unused, out_4330195312054247132);
}
void car_h_24(double *state, double *unused, double *out_3085904839322552657) {
  h_24(state, unused, out_3085904839322552657);
}
void car_H_24(double *state, double *unused, double *out_7915516081804143058) {
  H_24(state, unused, out_7915516081804143058);
}
void car_h_30(double *state, double *unused, double *out_7140643714536136026) {
  h_30(state, unused, out_7140643714536136026);
}
void car_H_30(double *state, double *unused, double *out_4459534259197487202) {
  H_30(state, unused, out_4459534259197487202);
}
void car_h_26(double *state, double *unused, double *out_6197133861634473591) {
  h_26(state, unused, out_6197133861634473591);
}
void car_H_26(double *state, double *unused, double *out_8071698630928303356) {
  H_26(state, unused, out_8071698630928303356);
}
void car_h_27(double *state, double *unused, double *out_2414164509159796270) {
  h_27(state, unused, out_2414164509159796270);
}
void car_H_27(double *state, double *unused, double *out_6634297570997912113) {
  H_27(state, unused, out_6634297570997912113);
}
void car_h_29(double *state, double *unused, double *out_2138970446875290381) {
  h_29(state, unused, out_2138970446875290381);
}
void car_H_29(double *state, double *unused, double *out_8347660297867463146) {
  H_29(state, unused, out_8347660297867463146);
}
void car_h_28(double *state, double *unused, double *out_4104612343895477230) {
  h_28(state, unused, out_4104612343895477230);
}
void car_H_28(double *state, double *unused, double *out_5016684758772557896) {
  H_28(state, unused, out_5016684758772557896);
}
void car_h_31(double *state, double *unused, double *out_5965206384191758748) {
  h_31(state, unused, out_5965206384191758748);
}
void car_H_31(double *state, double *unused, double *out_4299549350177286704) {
  H_31(state, unused, out_4299549350177286704);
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
