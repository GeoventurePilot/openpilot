#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3542186203632260269) {
   out_3542186203632260269[0] = delta_x[0] + nom_x[0];
   out_3542186203632260269[1] = delta_x[1] + nom_x[1];
   out_3542186203632260269[2] = delta_x[2] + nom_x[2];
   out_3542186203632260269[3] = delta_x[3] + nom_x[3];
   out_3542186203632260269[4] = delta_x[4] + nom_x[4];
   out_3542186203632260269[5] = delta_x[5] + nom_x[5];
   out_3542186203632260269[6] = delta_x[6] + nom_x[6];
   out_3542186203632260269[7] = delta_x[7] + nom_x[7];
   out_3542186203632260269[8] = delta_x[8] + nom_x[8];
   out_3542186203632260269[9] = delta_x[9] + nom_x[9];
   out_3542186203632260269[10] = delta_x[10] + nom_x[10];
   out_3542186203632260269[11] = delta_x[11] + nom_x[11];
   out_3542186203632260269[12] = delta_x[12] + nom_x[12];
   out_3542186203632260269[13] = delta_x[13] + nom_x[13];
   out_3542186203632260269[14] = delta_x[14] + nom_x[14];
   out_3542186203632260269[15] = delta_x[15] + nom_x[15];
   out_3542186203632260269[16] = delta_x[16] + nom_x[16];
   out_3542186203632260269[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9162936054341778322) {
   out_9162936054341778322[0] = -nom_x[0] + true_x[0];
   out_9162936054341778322[1] = -nom_x[1] + true_x[1];
   out_9162936054341778322[2] = -nom_x[2] + true_x[2];
   out_9162936054341778322[3] = -nom_x[3] + true_x[3];
   out_9162936054341778322[4] = -nom_x[4] + true_x[4];
   out_9162936054341778322[5] = -nom_x[5] + true_x[5];
   out_9162936054341778322[6] = -nom_x[6] + true_x[6];
   out_9162936054341778322[7] = -nom_x[7] + true_x[7];
   out_9162936054341778322[8] = -nom_x[8] + true_x[8];
   out_9162936054341778322[9] = -nom_x[9] + true_x[9];
   out_9162936054341778322[10] = -nom_x[10] + true_x[10];
   out_9162936054341778322[11] = -nom_x[11] + true_x[11];
   out_9162936054341778322[12] = -nom_x[12] + true_x[12];
   out_9162936054341778322[13] = -nom_x[13] + true_x[13];
   out_9162936054341778322[14] = -nom_x[14] + true_x[14];
   out_9162936054341778322[15] = -nom_x[15] + true_x[15];
   out_9162936054341778322[16] = -nom_x[16] + true_x[16];
   out_9162936054341778322[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5724702598188012018) {
   out_5724702598188012018[0] = 1.0;
   out_5724702598188012018[1] = 0.0;
   out_5724702598188012018[2] = 0.0;
   out_5724702598188012018[3] = 0.0;
   out_5724702598188012018[4] = 0.0;
   out_5724702598188012018[5] = 0.0;
   out_5724702598188012018[6] = 0.0;
   out_5724702598188012018[7] = 0.0;
   out_5724702598188012018[8] = 0.0;
   out_5724702598188012018[9] = 0.0;
   out_5724702598188012018[10] = 0.0;
   out_5724702598188012018[11] = 0.0;
   out_5724702598188012018[12] = 0.0;
   out_5724702598188012018[13] = 0.0;
   out_5724702598188012018[14] = 0.0;
   out_5724702598188012018[15] = 0.0;
   out_5724702598188012018[16] = 0.0;
   out_5724702598188012018[17] = 0.0;
   out_5724702598188012018[18] = 0.0;
   out_5724702598188012018[19] = 1.0;
   out_5724702598188012018[20] = 0.0;
   out_5724702598188012018[21] = 0.0;
   out_5724702598188012018[22] = 0.0;
   out_5724702598188012018[23] = 0.0;
   out_5724702598188012018[24] = 0.0;
   out_5724702598188012018[25] = 0.0;
   out_5724702598188012018[26] = 0.0;
   out_5724702598188012018[27] = 0.0;
   out_5724702598188012018[28] = 0.0;
   out_5724702598188012018[29] = 0.0;
   out_5724702598188012018[30] = 0.0;
   out_5724702598188012018[31] = 0.0;
   out_5724702598188012018[32] = 0.0;
   out_5724702598188012018[33] = 0.0;
   out_5724702598188012018[34] = 0.0;
   out_5724702598188012018[35] = 0.0;
   out_5724702598188012018[36] = 0.0;
   out_5724702598188012018[37] = 0.0;
   out_5724702598188012018[38] = 1.0;
   out_5724702598188012018[39] = 0.0;
   out_5724702598188012018[40] = 0.0;
   out_5724702598188012018[41] = 0.0;
   out_5724702598188012018[42] = 0.0;
   out_5724702598188012018[43] = 0.0;
   out_5724702598188012018[44] = 0.0;
   out_5724702598188012018[45] = 0.0;
   out_5724702598188012018[46] = 0.0;
   out_5724702598188012018[47] = 0.0;
   out_5724702598188012018[48] = 0.0;
   out_5724702598188012018[49] = 0.0;
   out_5724702598188012018[50] = 0.0;
   out_5724702598188012018[51] = 0.0;
   out_5724702598188012018[52] = 0.0;
   out_5724702598188012018[53] = 0.0;
   out_5724702598188012018[54] = 0.0;
   out_5724702598188012018[55] = 0.0;
   out_5724702598188012018[56] = 0.0;
   out_5724702598188012018[57] = 1.0;
   out_5724702598188012018[58] = 0.0;
   out_5724702598188012018[59] = 0.0;
   out_5724702598188012018[60] = 0.0;
   out_5724702598188012018[61] = 0.0;
   out_5724702598188012018[62] = 0.0;
   out_5724702598188012018[63] = 0.0;
   out_5724702598188012018[64] = 0.0;
   out_5724702598188012018[65] = 0.0;
   out_5724702598188012018[66] = 0.0;
   out_5724702598188012018[67] = 0.0;
   out_5724702598188012018[68] = 0.0;
   out_5724702598188012018[69] = 0.0;
   out_5724702598188012018[70] = 0.0;
   out_5724702598188012018[71] = 0.0;
   out_5724702598188012018[72] = 0.0;
   out_5724702598188012018[73] = 0.0;
   out_5724702598188012018[74] = 0.0;
   out_5724702598188012018[75] = 0.0;
   out_5724702598188012018[76] = 1.0;
   out_5724702598188012018[77] = 0.0;
   out_5724702598188012018[78] = 0.0;
   out_5724702598188012018[79] = 0.0;
   out_5724702598188012018[80] = 0.0;
   out_5724702598188012018[81] = 0.0;
   out_5724702598188012018[82] = 0.0;
   out_5724702598188012018[83] = 0.0;
   out_5724702598188012018[84] = 0.0;
   out_5724702598188012018[85] = 0.0;
   out_5724702598188012018[86] = 0.0;
   out_5724702598188012018[87] = 0.0;
   out_5724702598188012018[88] = 0.0;
   out_5724702598188012018[89] = 0.0;
   out_5724702598188012018[90] = 0.0;
   out_5724702598188012018[91] = 0.0;
   out_5724702598188012018[92] = 0.0;
   out_5724702598188012018[93] = 0.0;
   out_5724702598188012018[94] = 0.0;
   out_5724702598188012018[95] = 1.0;
   out_5724702598188012018[96] = 0.0;
   out_5724702598188012018[97] = 0.0;
   out_5724702598188012018[98] = 0.0;
   out_5724702598188012018[99] = 0.0;
   out_5724702598188012018[100] = 0.0;
   out_5724702598188012018[101] = 0.0;
   out_5724702598188012018[102] = 0.0;
   out_5724702598188012018[103] = 0.0;
   out_5724702598188012018[104] = 0.0;
   out_5724702598188012018[105] = 0.0;
   out_5724702598188012018[106] = 0.0;
   out_5724702598188012018[107] = 0.0;
   out_5724702598188012018[108] = 0.0;
   out_5724702598188012018[109] = 0.0;
   out_5724702598188012018[110] = 0.0;
   out_5724702598188012018[111] = 0.0;
   out_5724702598188012018[112] = 0.0;
   out_5724702598188012018[113] = 0.0;
   out_5724702598188012018[114] = 1.0;
   out_5724702598188012018[115] = 0.0;
   out_5724702598188012018[116] = 0.0;
   out_5724702598188012018[117] = 0.0;
   out_5724702598188012018[118] = 0.0;
   out_5724702598188012018[119] = 0.0;
   out_5724702598188012018[120] = 0.0;
   out_5724702598188012018[121] = 0.0;
   out_5724702598188012018[122] = 0.0;
   out_5724702598188012018[123] = 0.0;
   out_5724702598188012018[124] = 0.0;
   out_5724702598188012018[125] = 0.0;
   out_5724702598188012018[126] = 0.0;
   out_5724702598188012018[127] = 0.0;
   out_5724702598188012018[128] = 0.0;
   out_5724702598188012018[129] = 0.0;
   out_5724702598188012018[130] = 0.0;
   out_5724702598188012018[131] = 0.0;
   out_5724702598188012018[132] = 0.0;
   out_5724702598188012018[133] = 1.0;
   out_5724702598188012018[134] = 0.0;
   out_5724702598188012018[135] = 0.0;
   out_5724702598188012018[136] = 0.0;
   out_5724702598188012018[137] = 0.0;
   out_5724702598188012018[138] = 0.0;
   out_5724702598188012018[139] = 0.0;
   out_5724702598188012018[140] = 0.0;
   out_5724702598188012018[141] = 0.0;
   out_5724702598188012018[142] = 0.0;
   out_5724702598188012018[143] = 0.0;
   out_5724702598188012018[144] = 0.0;
   out_5724702598188012018[145] = 0.0;
   out_5724702598188012018[146] = 0.0;
   out_5724702598188012018[147] = 0.0;
   out_5724702598188012018[148] = 0.0;
   out_5724702598188012018[149] = 0.0;
   out_5724702598188012018[150] = 0.0;
   out_5724702598188012018[151] = 0.0;
   out_5724702598188012018[152] = 1.0;
   out_5724702598188012018[153] = 0.0;
   out_5724702598188012018[154] = 0.0;
   out_5724702598188012018[155] = 0.0;
   out_5724702598188012018[156] = 0.0;
   out_5724702598188012018[157] = 0.0;
   out_5724702598188012018[158] = 0.0;
   out_5724702598188012018[159] = 0.0;
   out_5724702598188012018[160] = 0.0;
   out_5724702598188012018[161] = 0.0;
   out_5724702598188012018[162] = 0.0;
   out_5724702598188012018[163] = 0.0;
   out_5724702598188012018[164] = 0.0;
   out_5724702598188012018[165] = 0.0;
   out_5724702598188012018[166] = 0.0;
   out_5724702598188012018[167] = 0.0;
   out_5724702598188012018[168] = 0.0;
   out_5724702598188012018[169] = 0.0;
   out_5724702598188012018[170] = 0.0;
   out_5724702598188012018[171] = 1.0;
   out_5724702598188012018[172] = 0.0;
   out_5724702598188012018[173] = 0.0;
   out_5724702598188012018[174] = 0.0;
   out_5724702598188012018[175] = 0.0;
   out_5724702598188012018[176] = 0.0;
   out_5724702598188012018[177] = 0.0;
   out_5724702598188012018[178] = 0.0;
   out_5724702598188012018[179] = 0.0;
   out_5724702598188012018[180] = 0.0;
   out_5724702598188012018[181] = 0.0;
   out_5724702598188012018[182] = 0.0;
   out_5724702598188012018[183] = 0.0;
   out_5724702598188012018[184] = 0.0;
   out_5724702598188012018[185] = 0.0;
   out_5724702598188012018[186] = 0.0;
   out_5724702598188012018[187] = 0.0;
   out_5724702598188012018[188] = 0.0;
   out_5724702598188012018[189] = 0.0;
   out_5724702598188012018[190] = 1.0;
   out_5724702598188012018[191] = 0.0;
   out_5724702598188012018[192] = 0.0;
   out_5724702598188012018[193] = 0.0;
   out_5724702598188012018[194] = 0.0;
   out_5724702598188012018[195] = 0.0;
   out_5724702598188012018[196] = 0.0;
   out_5724702598188012018[197] = 0.0;
   out_5724702598188012018[198] = 0.0;
   out_5724702598188012018[199] = 0.0;
   out_5724702598188012018[200] = 0.0;
   out_5724702598188012018[201] = 0.0;
   out_5724702598188012018[202] = 0.0;
   out_5724702598188012018[203] = 0.0;
   out_5724702598188012018[204] = 0.0;
   out_5724702598188012018[205] = 0.0;
   out_5724702598188012018[206] = 0.0;
   out_5724702598188012018[207] = 0.0;
   out_5724702598188012018[208] = 0.0;
   out_5724702598188012018[209] = 1.0;
   out_5724702598188012018[210] = 0.0;
   out_5724702598188012018[211] = 0.0;
   out_5724702598188012018[212] = 0.0;
   out_5724702598188012018[213] = 0.0;
   out_5724702598188012018[214] = 0.0;
   out_5724702598188012018[215] = 0.0;
   out_5724702598188012018[216] = 0.0;
   out_5724702598188012018[217] = 0.0;
   out_5724702598188012018[218] = 0.0;
   out_5724702598188012018[219] = 0.0;
   out_5724702598188012018[220] = 0.0;
   out_5724702598188012018[221] = 0.0;
   out_5724702598188012018[222] = 0.0;
   out_5724702598188012018[223] = 0.0;
   out_5724702598188012018[224] = 0.0;
   out_5724702598188012018[225] = 0.0;
   out_5724702598188012018[226] = 0.0;
   out_5724702598188012018[227] = 0.0;
   out_5724702598188012018[228] = 1.0;
   out_5724702598188012018[229] = 0.0;
   out_5724702598188012018[230] = 0.0;
   out_5724702598188012018[231] = 0.0;
   out_5724702598188012018[232] = 0.0;
   out_5724702598188012018[233] = 0.0;
   out_5724702598188012018[234] = 0.0;
   out_5724702598188012018[235] = 0.0;
   out_5724702598188012018[236] = 0.0;
   out_5724702598188012018[237] = 0.0;
   out_5724702598188012018[238] = 0.0;
   out_5724702598188012018[239] = 0.0;
   out_5724702598188012018[240] = 0.0;
   out_5724702598188012018[241] = 0.0;
   out_5724702598188012018[242] = 0.0;
   out_5724702598188012018[243] = 0.0;
   out_5724702598188012018[244] = 0.0;
   out_5724702598188012018[245] = 0.0;
   out_5724702598188012018[246] = 0.0;
   out_5724702598188012018[247] = 1.0;
   out_5724702598188012018[248] = 0.0;
   out_5724702598188012018[249] = 0.0;
   out_5724702598188012018[250] = 0.0;
   out_5724702598188012018[251] = 0.0;
   out_5724702598188012018[252] = 0.0;
   out_5724702598188012018[253] = 0.0;
   out_5724702598188012018[254] = 0.0;
   out_5724702598188012018[255] = 0.0;
   out_5724702598188012018[256] = 0.0;
   out_5724702598188012018[257] = 0.0;
   out_5724702598188012018[258] = 0.0;
   out_5724702598188012018[259] = 0.0;
   out_5724702598188012018[260] = 0.0;
   out_5724702598188012018[261] = 0.0;
   out_5724702598188012018[262] = 0.0;
   out_5724702598188012018[263] = 0.0;
   out_5724702598188012018[264] = 0.0;
   out_5724702598188012018[265] = 0.0;
   out_5724702598188012018[266] = 1.0;
   out_5724702598188012018[267] = 0.0;
   out_5724702598188012018[268] = 0.0;
   out_5724702598188012018[269] = 0.0;
   out_5724702598188012018[270] = 0.0;
   out_5724702598188012018[271] = 0.0;
   out_5724702598188012018[272] = 0.0;
   out_5724702598188012018[273] = 0.0;
   out_5724702598188012018[274] = 0.0;
   out_5724702598188012018[275] = 0.0;
   out_5724702598188012018[276] = 0.0;
   out_5724702598188012018[277] = 0.0;
   out_5724702598188012018[278] = 0.0;
   out_5724702598188012018[279] = 0.0;
   out_5724702598188012018[280] = 0.0;
   out_5724702598188012018[281] = 0.0;
   out_5724702598188012018[282] = 0.0;
   out_5724702598188012018[283] = 0.0;
   out_5724702598188012018[284] = 0.0;
   out_5724702598188012018[285] = 1.0;
   out_5724702598188012018[286] = 0.0;
   out_5724702598188012018[287] = 0.0;
   out_5724702598188012018[288] = 0.0;
   out_5724702598188012018[289] = 0.0;
   out_5724702598188012018[290] = 0.0;
   out_5724702598188012018[291] = 0.0;
   out_5724702598188012018[292] = 0.0;
   out_5724702598188012018[293] = 0.0;
   out_5724702598188012018[294] = 0.0;
   out_5724702598188012018[295] = 0.0;
   out_5724702598188012018[296] = 0.0;
   out_5724702598188012018[297] = 0.0;
   out_5724702598188012018[298] = 0.0;
   out_5724702598188012018[299] = 0.0;
   out_5724702598188012018[300] = 0.0;
   out_5724702598188012018[301] = 0.0;
   out_5724702598188012018[302] = 0.0;
   out_5724702598188012018[303] = 0.0;
   out_5724702598188012018[304] = 1.0;
   out_5724702598188012018[305] = 0.0;
   out_5724702598188012018[306] = 0.0;
   out_5724702598188012018[307] = 0.0;
   out_5724702598188012018[308] = 0.0;
   out_5724702598188012018[309] = 0.0;
   out_5724702598188012018[310] = 0.0;
   out_5724702598188012018[311] = 0.0;
   out_5724702598188012018[312] = 0.0;
   out_5724702598188012018[313] = 0.0;
   out_5724702598188012018[314] = 0.0;
   out_5724702598188012018[315] = 0.0;
   out_5724702598188012018[316] = 0.0;
   out_5724702598188012018[317] = 0.0;
   out_5724702598188012018[318] = 0.0;
   out_5724702598188012018[319] = 0.0;
   out_5724702598188012018[320] = 0.0;
   out_5724702598188012018[321] = 0.0;
   out_5724702598188012018[322] = 0.0;
   out_5724702598188012018[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7072873377769558676) {
   out_7072873377769558676[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7072873377769558676[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7072873377769558676[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7072873377769558676[3] = dt*state[12] + state[3];
   out_7072873377769558676[4] = dt*state[13] + state[4];
   out_7072873377769558676[5] = dt*state[14] + state[5];
   out_7072873377769558676[6] = state[6];
   out_7072873377769558676[7] = state[7];
   out_7072873377769558676[8] = state[8];
   out_7072873377769558676[9] = state[9];
   out_7072873377769558676[10] = state[10];
   out_7072873377769558676[11] = state[11];
   out_7072873377769558676[12] = state[12];
   out_7072873377769558676[13] = state[13];
   out_7072873377769558676[14] = state[14];
   out_7072873377769558676[15] = state[15];
   out_7072873377769558676[16] = state[16];
   out_7072873377769558676[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1280124944592567176) {
   out_1280124944592567176[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1280124944592567176[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1280124944592567176[2] = 0;
   out_1280124944592567176[3] = 0;
   out_1280124944592567176[4] = 0;
   out_1280124944592567176[5] = 0;
   out_1280124944592567176[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1280124944592567176[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1280124944592567176[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1280124944592567176[9] = 0;
   out_1280124944592567176[10] = 0;
   out_1280124944592567176[11] = 0;
   out_1280124944592567176[12] = 0;
   out_1280124944592567176[13] = 0;
   out_1280124944592567176[14] = 0;
   out_1280124944592567176[15] = 0;
   out_1280124944592567176[16] = 0;
   out_1280124944592567176[17] = 0;
   out_1280124944592567176[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1280124944592567176[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1280124944592567176[20] = 0;
   out_1280124944592567176[21] = 0;
   out_1280124944592567176[22] = 0;
   out_1280124944592567176[23] = 0;
   out_1280124944592567176[24] = 0;
   out_1280124944592567176[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1280124944592567176[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1280124944592567176[27] = 0;
   out_1280124944592567176[28] = 0;
   out_1280124944592567176[29] = 0;
   out_1280124944592567176[30] = 0;
   out_1280124944592567176[31] = 0;
   out_1280124944592567176[32] = 0;
   out_1280124944592567176[33] = 0;
   out_1280124944592567176[34] = 0;
   out_1280124944592567176[35] = 0;
   out_1280124944592567176[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1280124944592567176[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1280124944592567176[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1280124944592567176[39] = 0;
   out_1280124944592567176[40] = 0;
   out_1280124944592567176[41] = 0;
   out_1280124944592567176[42] = 0;
   out_1280124944592567176[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1280124944592567176[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1280124944592567176[45] = 0;
   out_1280124944592567176[46] = 0;
   out_1280124944592567176[47] = 0;
   out_1280124944592567176[48] = 0;
   out_1280124944592567176[49] = 0;
   out_1280124944592567176[50] = 0;
   out_1280124944592567176[51] = 0;
   out_1280124944592567176[52] = 0;
   out_1280124944592567176[53] = 0;
   out_1280124944592567176[54] = 0;
   out_1280124944592567176[55] = 0;
   out_1280124944592567176[56] = 0;
   out_1280124944592567176[57] = 1;
   out_1280124944592567176[58] = 0;
   out_1280124944592567176[59] = 0;
   out_1280124944592567176[60] = 0;
   out_1280124944592567176[61] = 0;
   out_1280124944592567176[62] = 0;
   out_1280124944592567176[63] = 0;
   out_1280124944592567176[64] = 0;
   out_1280124944592567176[65] = 0;
   out_1280124944592567176[66] = dt;
   out_1280124944592567176[67] = 0;
   out_1280124944592567176[68] = 0;
   out_1280124944592567176[69] = 0;
   out_1280124944592567176[70] = 0;
   out_1280124944592567176[71] = 0;
   out_1280124944592567176[72] = 0;
   out_1280124944592567176[73] = 0;
   out_1280124944592567176[74] = 0;
   out_1280124944592567176[75] = 0;
   out_1280124944592567176[76] = 1;
   out_1280124944592567176[77] = 0;
   out_1280124944592567176[78] = 0;
   out_1280124944592567176[79] = 0;
   out_1280124944592567176[80] = 0;
   out_1280124944592567176[81] = 0;
   out_1280124944592567176[82] = 0;
   out_1280124944592567176[83] = 0;
   out_1280124944592567176[84] = 0;
   out_1280124944592567176[85] = dt;
   out_1280124944592567176[86] = 0;
   out_1280124944592567176[87] = 0;
   out_1280124944592567176[88] = 0;
   out_1280124944592567176[89] = 0;
   out_1280124944592567176[90] = 0;
   out_1280124944592567176[91] = 0;
   out_1280124944592567176[92] = 0;
   out_1280124944592567176[93] = 0;
   out_1280124944592567176[94] = 0;
   out_1280124944592567176[95] = 1;
   out_1280124944592567176[96] = 0;
   out_1280124944592567176[97] = 0;
   out_1280124944592567176[98] = 0;
   out_1280124944592567176[99] = 0;
   out_1280124944592567176[100] = 0;
   out_1280124944592567176[101] = 0;
   out_1280124944592567176[102] = 0;
   out_1280124944592567176[103] = 0;
   out_1280124944592567176[104] = dt;
   out_1280124944592567176[105] = 0;
   out_1280124944592567176[106] = 0;
   out_1280124944592567176[107] = 0;
   out_1280124944592567176[108] = 0;
   out_1280124944592567176[109] = 0;
   out_1280124944592567176[110] = 0;
   out_1280124944592567176[111] = 0;
   out_1280124944592567176[112] = 0;
   out_1280124944592567176[113] = 0;
   out_1280124944592567176[114] = 1;
   out_1280124944592567176[115] = 0;
   out_1280124944592567176[116] = 0;
   out_1280124944592567176[117] = 0;
   out_1280124944592567176[118] = 0;
   out_1280124944592567176[119] = 0;
   out_1280124944592567176[120] = 0;
   out_1280124944592567176[121] = 0;
   out_1280124944592567176[122] = 0;
   out_1280124944592567176[123] = 0;
   out_1280124944592567176[124] = 0;
   out_1280124944592567176[125] = 0;
   out_1280124944592567176[126] = 0;
   out_1280124944592567176[127] = 0;
   out_1280124944592567176[128] = 0;
   out_1280124944592567176[129] = 0;
   out_1280124944592567176[130] = 0;
   out_1280124944592567176[131] = 0;
   out_1280124944592567176[132] = 0;
   out_1280124944592567176[133] = 1;
   out_1280124944592567176[134] = 0;
   out_1280124944592567176[135] = 0;
   out_1280124944592567176[136] = 0;
   out_1280124944592567176[137] = 0;
   out_1280124944592567176[138] = 0;
   out_1280124944592567176[139] = 0;
   out_1280124944592567176[140] = 0;
   out_1280124944592567176[141] = 0;
   out_1280124944592567176[142] = 0;
   out_1280124944592567176[143] = 0;
   out_1280124944592567176[144] = 0;
   out_1280124944592567176[145] = 0;
   out_1280124944592567176[146] = 0;
   out_1280124944592567176[147] = 0;
   out_1280124944592567176[148] = 0;
   out_1280124944592567176[149] = 0;
   out_1280124944592567176[150] = 0;
   out_1280124944592567176[151] = 0;
   out_1280124944592567176[152] = 1;
   out_1280124944592567176[153] = 0;
   out_1280124944592567176[154] = 0;
   out_1280124944592567176[155] = 0;
   out_1280124944592567176[156] = 0;
   out_1280124944592567176[157] = 0;
   out_1280124944592567176[158] = 0;
   out_1280124944592567176[159] = 0;
   out_1280124944592567176[160] = 0;
   out_1280124944592567176[161] = 0;
   out_1280124944592567176[162] = 0;
   out_1280124944592567176[163] = 0;
   out_1280124944592567176[164] = 0;
   out_1280124944592567176[165] = 0;
   out_1280124944592567176[166] = 0;
   out_1280124944592567176[167] = 0;
   out_1280124944592567176[168] = 0;
   out_1280124944592567176[169] = 0;
   out_1280124944592567176[170] = 0;
   out_1280124944592567176[171] = 1;
   out_1280124944592567176[172] = 0;
   out_1280124944592567176[173] = 0;
   out_1280124944592567176[174] = 0;
   out_1280124944592567176[175] = 0;
   out_1280124944592567176[176] = 0;
   out_1280124944592567176[177] = 0;
   out_1280124944592567176[178] = 0;
   out_1280124944592567176[179] = 0;
   out_1280124944592567176[180] = 0;
   out_1280124944592567176[181] = 0;
   out_1280124944592567176[182] = 0;
   out_1280124944592567176[183] = 0;
   out_1280124944592567176[184] = 0;
   out_1280124944592567176[185] = 0;
   out_1280124944592567176[186] = 0;
   out_1280124944592567176[187] = 0;
   out_1280124944592567176[188] = 0;
   out_1280124944592567176[189] = 0;
   out_1280124944592567176[190] = 1;
   out_1280124944592567176[191] = 0;
   out_1280124944592567176[192] = 0;
   out_1280124944592567176[193] = 0;
   out_1280124944592567176[194] = 0;
   out_1280124944592567176[195] = 0;
   out_1280124944592567176[196] = 0;
   out_1280124944592567176[197] = 0;
   out_1280124944592567176[198] = 0;
   out_1280124944592567176[199] = 0;
   out_1280124944592567176[200] = 0;
   out_1280124944592567176[201] = 0;
   out_1280124944592567176[202] = 0;
   out_1280124944592567176[203] = 0;
   out_1280124944592567176[204] = 0;
   out_1280124944592567176[205] = 0;
   out_1280124944592567176[206] = 0;
   out_1280124944592567176[207] = 0;
   out_1280124944592567176[208] = 0;
   out_1280124944592567176[209] = 1;
   out_1280124944592567176[210] = 0;
   out_1280124944592567176[211] = 0;
   out_1280124944592567176[212] = 0;
   out_1280124944592567176[213] = 0;
   out_1280124944592567176[214] = 0;
   out_1280124944592567176[215] = 0;
   out_1280124944592567176[216] = 0;
   out_1280124944592567176[217] = 0;
   out_1280124944592567176[218] = 0;
   out_1280124944592567176[219] = 0;
   out_1280124944592567176[220] = 0;
   out_1280124944592567176[221] = 0;
   out_1280124944592567176[222] = 0;
   out_1280124944592567176[223] = 0;
   out_1280124944592567176[224] = 0;
   out_1280124944592567176[225] = 0;
   out_1280124944592567176[226] = 0;
   out_1280124944592567176[227] = 0;
   out_1280124944592567176[228] = 1;
   out_1280124944592567176[229] = 0;
   out_1280124944592567176[230] = 0;
   out_1280124944592567176[231] = 0;
   out_1280124944592567176[232] = 0;
   out_1280124944592567176[233] = 0;
   out_1280124944592567176[234] = 0;
   out_1280124944592567176[235] = 0;
   out_1280124944592567176[236] = 0;
   out_1280124944592567176[237] = 0;
   out_1280124944592567176[238] = 0;
   out_1280124944592567176[239] = 0;
   out_1280124944592567176[240] = 0;
   out_1280124944592567176[241] = 0;
   out_1280124944592567176[242] = 0;
   out_1280124944592567176[243] = 0;
   out_1280124944592567176[244] = 0;
   out_1280124944592567176[245] = 0;
   out_1280124944592567176[246] = 0;
   out_1280124944592567176[247] = 1;
   out_1280124944592567176[248] = 0;
   out_1280124944592567176[249] = 0;
   out_1280124944592567176[250] = 0;
   out_1280124944592567176[251] = 0;
   out_1280124944592567176[252] = 0;
   out_1280124944592567176[253] = 0;
   out_1280124944592567176[254] = 0;
   out_1280124944592567176[255] = 0;
   out_1280124944592567176[256] = 0;
   out_1280124944592567176[257] = 0;
   out_1280124944592567176[258] = 0;
   out_1280124944592567176[259] = 0;
   out_1280124944592567176[260] = 0;
   out_1280124944592567176[261] = 0;
   out_1280124944592567176[262] = 0;
   out_1280124944592567176[263] = 0;
   out_1280124944592567176[264] = 0;
   out_1280124944592567176[265] = 0;
   out_1280124944592567176[266] = 1;
   out_1280124944592567176[267] = 0;
   out_1280124944592567176[268] = 0;
   out_1280124944592567176[269] = 0;
   out_1280124944592567176[270] = 0;
   out_1280124944592567176[271] = 0;
   out_1280124944592567176[272] = 0;
   out_1280124944592567176[273] = 0;
   out_1280124944592567176[274] = 0;
   out_1280124944592567176[275] = 0;
   out_1280124944592567176[276] = 0;
   out_1280124944592567176[277] = 0;
   out_1280124944592567176[278] = 0;
   out_1280124944592567176[279] = 0;
   out_1280124944592567176[280] = 0;
   out_1280124944592567176[281] = 0;
   out_1280124944592567176[282] = 0;
   out_1280124944592567176[283] = 0;
   out_1280124944592567176[284] = 0;
   out_1280124944592567176[285] = 1;
   out_1280124944592567176[286] = 0;
   out_1280124944592567176[287] = 0;
   out_1280124944592567176[288] = 0;
   out_1280124944592567176[289] = 0;
   out_1280124944592567176[290] = 0;
   out_1280124944592567176[291] = 0;
   out_1280124944592567176[292] = 0;
   out_1280124944592567176[293] = 0;
   out_1280124944592567176[294] = 0;
   out_1280124944592567176[295] = 0;
   out_1280124944592567176[296] = 0;
   out_1280124944592567176[297] = 0;
   out_1280124944592567176[298] = 0;
   out_1280124944592567176[299] = 0;
   out_1280124944592567176[300] = 0;
   out_1280124944592567176[301] = 0;
   out_1280124944592567176[302] = 0;
   out_1280124944592567176[303] = 0;
   out_1280124944592567176[304] = 1;
   out_1280124944592567176[305] = 0;
   out_1280124944592567176[306] = 0;
   out_1280124944592567176[307] = 0;
   out_1280124944592567176[308] = 0;
   out_1280124944592567176[309] = 0;
   out_1280124944592567176[310] = 0;
   out_1280124944592567176[311] = 0;
   out_1280124944592567176[312] = 0;
   out_1280124944592567176[313] = 0;
   out_1280124944592567176[314] = 0;
   out_1280124944592567176[315] = 0;
   out_1280124944592567176[316] = 0;
   out_1280124944592567176[317] = 0;
   out_1280124944592567176[318] = 0;
   out_1280124944592567176[319] = 0;
   out_1280124944592567176[320] = 0;
   out_1280124944592567176[321] = 0;
   out_1280124944592567176[322] = 0;
   out_1280124944592567176[323] = 1;
}
void h_4(double *state, double *unused, double *out_5661946498659896711) {
   out_5661946498659896711[0] = state[6] + state[9];
   out_5661946498659896711[1] = state[7] + state[10];
   out_5661946498659896711[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6922650080070910122) {
   out_6922650080070910122[0] = 0;
   out_6922650080070910122[1] = 0;
   out_6922650080070910122[2] = 0;
   out_6922650080070910122[3] = 0;
   out_6922650080070910122[4] = 0;
   out_6922650080070910122[5] = 0;
   out_6922650080070910122[6] = 1;
   out_6922650080070910122[7] = 0;
   out_6922650080070910122[8] = 0;
   out_6922650080070910122[9] = 1;
   out_6922650080070910122[10] = 0;
   out_6922650080070910122[11] = 0;
   out_6922650080070910122[12] = 0;
   out_6922650080070910122[13] = 0;
   out_6922650080070910122[14] = 0;
   out_6922650080070910122[15] = 0;
   out_6922650080070910122[16] = 0;
   out_6922650080070910122[17] = 0;
   out_6922650080070910122[18] = 0;
   out_6922650080070910122[19] = 0;
   out_6922650080070910122[20] = 0;
   out_6922650080070910122[21] = 0;
   out_6922650080070910122[22] = 0;
   out_6922650080070910122[23] = 0;
   out_6922650080070910122[24] = 0;
   out_6922650080070910122[25] = 1;
   out_6922650080070910122[26] = 0;
   out_6922650080070910122[27] = 0;
   out_6922650080070910122[28] = 1;
   out_6922650080070910122[29] = 0;
   out_6922650080070910122[30] = 0;
   out_6922650080070910122[31] = 0;
   out_6922650080070910122[32] = 0;
   out_6922650080070910122[33] = 0;
   out_6922650080070910122[34] = 0;
   out_6922650080070910122[35] = 0;
   out_6922650080070910122[36] = 0;
   out_6922650080070910122[37] = 0;
   out_6922650080070910122[38] = 0;
   out_6922650080070910122[39] = 0;
   out_6922650080070910122[40] = 0;
   out_6922650080070910122[41] = 0;
   out_6922650080070910122[42] = 0;
   out_6922650080070910122[43] = 0;
   out_6922650080070910122[44] = 1;
   out_6922650080070910122[45] = 0;
   out_6922650080070910122[46] = 0;
   out_6922650080070910122[47] = 1;
   out_6922650080070910122[48] = 0;
   out_6922650080070910122[49] = 0;
   out_6922650080070910122[50] = 0;
   out_6922650080070910122[51] = 0;
   out_6922650080070910122[52] = 0;
   out_6922650080070910122[53] = 0;
}
void h_10(double *state, double *unused, double *out_6590105294353728380) {
   out_6590105294353728380[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6590105294353728380[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6590105294353728380[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1724870573356851132) {
   out_1724870573356851132[0] = 0;
   out_1724870573356851132[1] = 9.8100000000000005*cos(state[1]);
   out_1724870573356851132[2] = 0;
   out_1724870573356851132[3] = 0;
   out_1724870573356851132[4] = -state[8];
   out_1724870573356851132[5] = state[7];
   out_1724870573356851132[6] = 0;
   out_1724870573356851132[7] = state[5];
   out_1724870573356851132[8] = -state[4];
   out_1724870573356851132[9] = 0;
   out_1724870573356851132[10] = 0;
   out_1724870573356851132[11] = 0;
   out_1724870573356851132[12] = 1;
   out_1724870573356851132[13] = 0;
   out_1724870573356851132[14] = 0;
   out_1724870573356851132[15] = 1;
   out_1724870573356851132[16] = 0;
   out_1724870573356851132[17] = 0;
   out_1724870573356851132[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1724870573356851132[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1724870573356851132[20] = 0;
   out_1724870573356851132[21] = state[8];
   out_1724870573356851132[22] = 0;
   out_1724870573356851132[23] = -state[6];
   out_1724870573356851132[24] = -state[5];
   out_1724870573356851132[25] = 0;
   out_1724870573356851132[26] = state[3];
   out_1724870573356851132[27] = 0;
   out_1724870573356851132[28] = 0;
   out_1724870573356851132[29] = 0;
   out_1724870573356851132[30] = 0;
   out_1724870573356851132[31] = 1;
   out_1724870573356851132[32] = 0;
   out_1724870573356851132[33] = 0;
   out_1724870573356851132[34] = 1;
   out_1724870573356851132[35] = 0;
   out_1724870573356851132[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1724870573356851132[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1724870573356851132[38] = 0;
   out_1724870573356851132[39] = -state[7];
   out_1724870573356851132[40] = state[6];
   out_1724870573356851132[41] = 0;
   out_1724870573356851132[42] = state[4];
   out_1724870573356851132[43] = -state[3];
   out_1724870573356851132[44] = 0;
   out_1724870573356851132[45] = 0;
   out_1724870573356851132[46] = 0;
   out_1724870573356851132[47] = 0;
   out_1724870573356851132[48] = 0;
   out_1724870573356851132[49] = 0;
   out_1724870573356851132[50] = 1;
   out_1724870573356851132[51] = 0;
   out_1724870573356851132[52] = 0;
   out_1724870573356851132[53] = 1;
}
void h_13(double *state, double *unused, double *out_4666596178089195677) {
   out_4666596178089195677[0] = state[3];
   out_4666596178089195677[1] = state[4];
   out_4666596178089195677[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8311820168306308693) {
   out_8311820168306308693[0] = 0;
   out_8311820168306308693[1] = 0;
   out_8311820168306308693[2] = 0;
   out_8311820168306308693[3] = 1;
   out_8311820168306308693[4] = 0;
   out_8311820168306308693[5] = 0;
   out_8311820168306308693[6] = 0;
   out_8311820168306308693[7] = 0;
   out_8311820168306308693[8] = 0;
   out_8311820168306308693[9] = 0;
   out_8311820168306308693[10] = 0;
   out_8311820168306308693[11] = 0;
   out_8311820168306308693[12] = 0;
   out_8311820168306308693[13] = 0;
   out_8311820168306308693[14] = 0;
   out_8311820168306308693[15] = 0;
   out_8311820168306308693[16] = 0;
   out_8311820168306308693[17] = 0;
   out_8311820168306308693[18] = 0;
   out_8311820168306308693[19] = 0;
   out_8311820168306308693[20] = 0;
   out_8311820168306308693[21] = 0;
   out_8311820168306308693[22] = 1;
   out_8311820168306308693[23] = 0;
   out_8311820168306308693[24] = 0;
   out_8311820168306308693[25] = 0;
   out_8311820168306308693[26] = 0;
   out_8311820168306308693[27] = 0;
   out_8311820168306308693[28] = 0;
   out_8311820168306308693[29] = 0;
   out_8311820168306308693[30] = 0;
   out_8311820168306308693[31] = 0;
   out_8311820168306308693[32] = 0;
   out_8311820168306308693[33] = 0;
   out_8311820168306308693[34] = 0;
   out_8311820168306308693[35] = 0;
   out_8311820168306308693[36] = 0;
   out_8311820168306308693[37] = 0;
   out_8311820168306308693[38] = 0;
   out_8311820168306308693[39] = 0;
   out_8311820168306308693[40] = 0;
   out_8311820168306308693[41] = 1;
   out_8311820168306308693[42] = 0;
   out_8311820168306308693[43] = 0;
   out_8311820168306308693[44] = 0;
   out_8311820168306308693[45] = 0;
   out_8311820168306308693[46] = 0;
   out_8311820168306308693[47] = 0;
   out_8311820168306308693[48] = 0;
   out_8311820168306308693[49] = 0;
   out_8311820168306308693[50] = 0;
   out_8311820168306308693[51] = 0;
   out_8311820168306308693[52] = 0;
   out_8311820168306308693[53] = 0;
}
void h_14(double *state, double *unused, double *out_3111019106651838527) {
   out_3111019106651838527[0] = state[6];
   out_3111019106651838527[1] = state[7];
   out_3111019106651838527[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7560853137299156965) {
   out_7560853137299156965[0] = 0;
   out_7560853137299156965[1] = 0;
   out_7560853137299156965[2] = 0;
   out_7560853137299156965[3] = 0;
   out_7560853137299156965[4] = 0;
   out_7560853137299156965[5] = 0;
   out_7560853137299156965[6] = 1;
   out_7560853137299156965[7] = 0;
   out_7560853137299156965[8] = 0;
   out_7560853137299156965[9] = 0;
   out_7560853137299156965[10] = 0;
   out_7560853137299156965[11] = 0;
   out_7560853137299156965[12] = 0;
   out_7560853137299156965[13] = 0;
   out_7560853137299156965[14] = 0;
   out_7560853137299156965[15] = 0;
   out_7560853137299156965[16] = 0;
   out_7560853137299156965[17] = 0;
   out_7560853137299156965[18] = 0;
   out_7560853137299156965[19] = 0;
   out_7560853137299156965[20] = 0;
   out_7560853137299156965[21] = 0;
   out_7560853137299156965[22] = 0;
   out_7560853137299156965[23] = 0;
   out_7560853137299156965[24] = 0;
   out_7560853137299156965[25] = 1;
   out_7560853137299156965[26] = 0;
   out_7560853137299156965[27] = 0;
   out_7560853137299156965[28] = 0;
   out_7560853137299156965[29] = 0;
   out_7560853137299156965[30] = 0;
   out_7560853137299156965[31] = 0;
   out_7560853137299156965[32] = 0;
   out_7560853137299156965[33] = 0;
   out_7560853137299156965[34] = 0;
   out_7560853137299156965[35] = 0;
   out_7560853137299156965[36] = 0;
   out_7560853137299156965[37] = 0;
   out_7560853137299156965[38] = 0;
   out_7560853137299156965[39] = 0;
   out_7560853137299156965[40] = 0;
   out_7560853137299156965[41] = 0;
   out_7560853137299156965[42] = 0;
   out_7560853137299156965[43] = 0;
   out_7560853137299156965[44] = 1;
   out_7560853137299156965[45] = 0;
   out_7560853137299156965[46] = 0;
   out_7560853137299156965[47] = 0;
   out_7560853137299156965[48] = 0;
   out_7560853137299156965[49] = 0;
   out_7560853137299156965[50] = 0;
   out_7560853137299156965[51] = 0;
   out_7560853137299156965[52] = 0;
   out_7560853137299156965[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_3542186203632260269) {
  err_fun(nom_x, delta_x, out_3542186203632260269);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9162936054341778322) {
  inv_err_fun(nom_x, true_x, out_9162936054341778322);
}
void pose_H_mod_fun(double *state, double *out_5724702598188012018) {
  H_mod_fun(state, out_5724702598188012018);
}
void pose_f_fun(double *state, double dt, double *out_7072873377769558676) {
  f_fun(state,  dt, out_7072873377769558676);
}
void pose_F_fun(double *state, double dt, double *out_1280124944592567176) {
  F_fun(state,  dt, out_1280124944592567176);
}
void pose_h_4(double *state, double *unused, double *out_5661946498659896711) {
  h_4(state, unused, out_5661946498659896711);
}
void pose_H_4(double *state, double *unused, double *out_6922650080070910122) {
  H_4(state, unused, out_6922650080070910122);
}
void pose_h_10(double *state, double *unused, double *out_6590105294353728380) {
  h_10(state, unused, out_6590105294353728380);
}
void pose_H_10(double *state, double *unused, double *out_1724870573356851132) {
  H_10(state, unused, out_1724870573356851132);
}
void pose_h_13(double *state, double *unused, double *out_4666596178089195677) {
  h_13(state, unused, out_4666596178089195677);
}
void pose_H_13(double *state, double *unused, double *out_8311820168306308693) {
  H_13(state, unused, out_8311820168306308693);
}
void pose_h_14(double *state, double *unused, double *out_3111019106651838527) {
  h_14(state, unused, out_3111019106651838527);
}
void pose_H_14(double *state, double *unused, double *out_7560853137299156965) {
  H_14(state, unused, out_7560853137299156965);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
