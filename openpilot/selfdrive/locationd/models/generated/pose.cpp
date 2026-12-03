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
void err_fun(double *nom_x, double *delta_x, double *out_512891280250969763) {
   out_512891280250969763[0] = delta_x[0] + nom_x[0];
   out_512891280250969763[1] = delta_x[1] + nom_x[1];
   out_512891280250969763[2] = delta_x[2] + nom_x[2];
   out_512891280250969763[3] = delta_x[3] + nom_x[3];
   out_512891280250969763[4] = delta_x[4] + nom_x[4];
   out_512891280250969763[5] = delta_x[5] + nom_x[5];
   out_512891280250969763[6] = delta_x[6] + nom_x[6];
   out_512891280250969763[7] = delta_x[7] + nom_x[7];
   out_512891280250969763[8] = delta_x[8] + nom_x[8];
   out_512891280250969763[9] = delta_x[9] + nom_x[9];
   out_512891280250969763[10] = delta_x[10] + nom_x[10];
   out_512891280250969763[11] = delta_x[11] + nom_x[11];
   out_512891280250969763[12] = delta_x[12] + nom_x[12];
   out_512891280250969763[13] = delta_x[13] + nom_x[13];
   out_512891280250969763[14] = delta_x[14] + nom_x[14];
   out_512891280250969763[15] = delta_x[15] + nom_x[15];
   out_512891280250969763[16] = delta_x[16] + nom_x[16];
   out_512891280250969763[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1091641088243950928) {
   out_1091641088243950928[0] = -nom_x[0] + true_x[0];
   out_1091641088243950928[1] = -nom_x[1] + true_x[1];
   out_1091641088243950928[2] = -nom_x[2] + true_x[2];
   out_1091641088243950928[3] = -nom_x[3] + true_x[3];
   out_1091641088243950928[4] = -nom_x[4] + true_x[4];
   out_1091641088243950928[5] = -nom_x[5] + true_x[5];
   out_1091641088243950928[6] = -nom_x[6] + true_x[6];
   out_1091641088243950928[7] = -nom_x[7] + true_x[7];
   out_1091641088243950928[8] = -nom_x[8] + true_x[8];
   out_1091641088243950928[9] = -nom_x[9] + true_x[9];
   out_1091641088243950928[10] = -nom_x[10] + true_x[10];
   out_1091641088243950928[11] = -nom_x[11] + true_x[11];
   out_1091641088243950928[12] = -nom_x[12] + true_x[12];
   out_1091641088243950928[13] = -nom_x[13] + true_x[13];
   out_1091641088243950928[14] = -nom_x[14] + true_x[14];
   out_1091641088243950928[15] = -nom_x[15] + true_x[15];
   out_1091641088243950928[16] = -nom_x[16] + true_x[16];
   out_1091641088243950928[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5001088794043345411) {
   out_5001088794043345411[0] = 1.0;
   out_5001088794043345411[1] = 0.0;
   out_5001088794043345411[2] = 0.0;
   out_5001088794043345411[3] = 0.0;
   out_5001088794043345411[4] = 0.0;
   out_5001088794043345411[5] = 0.0;
   out_5001088794043345411[6] = 0.0;
   out_5001088794043345411[7] = 0.0;
   out_5001088794043345411[8] = 0.0;
   out_5001088794043345411[9] = 0.0;
   out_5001088794043345411[10] = 0.0;
   out_5001088794043345411[11] = 0.0;
   out_5001088794043345411[12] = 0.0;
   out_5001088794043345411[13] = 0.0;
   out_5001088794043345411[14] = 0.0;
   out_5001088794043345411[15] = 0.0;
   out_5001088794043345411[16] = 0.0;
   out_5001088794043345411[17] = 0.0;
   out_5001088794043345411[18] = 0.0;
   out_5001088794043345411[19] = 1.0;
   out_5001088794043345411[20] = 0.0;
   out_5001088794043345411[21] = 0.0;
   out_5001088794043345411[22] = 0.0;
   out_5001088794043345411[23] = 0.0;
   out_5001088794043345411[24] = 0.0;
   out_5001088794043345411[25] = 0.0;
   out_5001088794043345411[26] = 0.0;
   out_5001088794043345411[27] = 0.0;
   out_5001088794043345411[28] = 0.0;
   out_5001088794043345411[29] = 0.0;
   out_5001088794043345411[30] = 0.0;
   out_5001088794043345411[31] = 0.0;
   out_5001088794043345411[32] = 0.0;
   out_5001088794043345411[33] = 0.0;
   out_5001088794043345411[34] = 0.0;
   out_5001088794043345411[35] = 0.0;
   out_5001088794043345411[36] = 0.0;
   out_5001088794043345411[37] = 0.0;
   out_5001088794043345411[38] = 1.0;
   out_5001088794043345411[39] = 0.0;
   out_5001088794043345411[40] = 0.0;
   out_5001088794043345411[41] = 0.0;
   out_5001088794043345411[42] = 0.0;
   out_5001088794043345411[43] = 0.0;
   out_5001088794043345411[44] = 0.0;
   out_5001088794043345411[45] = 0.0;
   out_5001088794043345411[46] = 0.0;
   out_5001088794043345411[47] = 0.0;
   out_5001088794043345411[48] = 0.0;
   out_5001088794043345411[49] = 0.0;
   out_5001088794043345411[50] = 0.0;
   out_5001088794043345411[51] = 0.0;
   out_5001088794043345411[52] = 0.0;
   out_5001088794043345411[53] = 0.0;
   out_5001088794043345411[54] = 0.0;
   out_5001088794043345411[55] = 0.0;
   out_5001088794043345411[56] = 0.0;
   out_5001088794043345411[57] = 1.0;
   out_5001088794043345411[58] = 0.0;
   out_5001088794043345411[59] = 0.0;
   out_5001088794043345411[60] = 0.0;
   out_5001088794043345411[61] = 0.0;
   out_5001088794043345411[62] = 0.0;
   out_5001088794043345411[63] = 0.0;
   out_5001088794043345411[64] = 0.0;
   out_5001088794043345411[65] = 0.0;
   out_5001088794043345411[66] = 0.0;
   out_5001088794043345411[67] = 0.0;
   out_5001088794043345411[68] = 0.0;
   out_5001088794043345411[69] = 0.0;
   out_5001088794043345411[70] = 0.0;
   out_5001088794043345411[71] = 0.0;
   out_5001088794043345411[72] = 0.0;
   out_5001088794043345411[73] = 0.0;
   out_5001088794043345411[74] = 0.0;
   out_5001088794043345411[75] = 0.0;
   out_5001088794043345411[76] = 1.0;
   out_5001088794043345411[77] = 0.0;
   out_5001088794043345411[78] = 0.0;
   out_5001088794043345411[79] = 0.0;
   out_5001088794043345411[80] = 0.0;
   out_5001088794043345411[81] = 0.0;
   out_5001088794043345411[82] = 0.0;
   out_5001088794043345411[83] = 0.0;
   out_5001088794043345411[84] = 0.0;
   out_5001088794043345411[85] = 0.0;
   out_5001088794043345411[86] = 0.0;
   out_5001088794043345411[87] = 0.0;
   out_5001088794043345411[88] = 0.0;
   out_5001088794043345411[89] = 0.0;
   out_5001088794043345411[90] = 0.0;
   out_5001088794043345411[91] = 0.0;
   out_5001088794043345411[92] = 0.0;
   out_5001088794043345411[93] = 0.0;
   out_5001088794043345411[94] = 0.0;
   out_5001088794043345411[95] = 1.0;
   out_5001088794043345411[96] = 0.0;
   out_5001088794043345411[97] = 0.0;
   out_5001088794043345411[98] = 0.0;
   out_5001088794043345411[99] = 0.0;
   out_5001088794043345411[100] = 0.0;
   out_5001088794043345411[101] = 0.0;
   out_5001088794043345411[102] = 0.0;
   out_5001088794043345411[103] = 0.0;
   out_5001088794043345411[104] = 0.0;
   out_5001088794043345411[105] = 0.0;
   out_5001088794043345411[106] = 0.0;
   out_5001088794043345411[107] = 0.0;
   out_5001088794043345411[108] = 0.0;
   out_5001088794043345411[109] = 0.0;
   out_5001088794043345411[110] = 0.0;
   out_5001088794043345411[111] = 0.0;
   out_5001088794043345411[112] = 0.0;
   out_5001088794043345411[113] = 0.0;
   out_5001088794043345411[114] = 1.0;
   out_5001088794043345411[115] = 0.0;
   out_5001088794043345411[116] = 0.0;
   out_5001088794043345411[117] = 0.0;
   out_5001088794043345411[118] = 0.0;
   out_5001088794043345411[119] = 0.0;
   out_5001088794043345411[120] = 0.0;
   out_5001088794043345411[121] = 0.0;
   out_5001088794043345411[122] = 0.0;
   out_5001088794043345411[123] = 0.0;
   out_5001088794043345411[124] = 0.0;
   out_5001088794043345411[125] = 0.0;
   out_5001088794043345411[126] = 0.0;
   out_5001088794043345411[127] = 0.0;
   out_5001088794043345411[128] = 0.0;
   out_5001088794043345411[129] = 0.0;
   out_5001088794043345411[130] = 0.0;
   out_5001088794043345411[131] = 0.0;
   out_5001088794043345411[132] = 0.0;
   out_5001088794043345411[133] = 1.0;
   out_5001088794043345411[134] = 0.0;
   out_5001088794043345411[135] = 0.0;
   out_5001088794043345411[136] = 0.0;
   out_5001088794043345411[137] = 0.0;
   out_5001088794043345411[138] = 0.0;
   out_5001088794043345411[139] = 0.0;
   out_5001088794043345411[140] = 0.0;
   out_5001088794043345411[141] = 0.0;
   out_5001088794043345411[142] = 0.0;
   out_5001088794043345411[143] = 0.0;
   out_5001088794043345411[144] = 0.0;
   out_5001088794043345411[145] = 0.0;
   out_5001088794043345411[146] = 0.0;
   out_5001088794043345411[147] = 0.0;
   out_5001088794043345411[148] = 0.0;
   out_5001088794043345411[149] = 0.0;
   out_5001088794043345411[150] = 0.0;
   out_5001088794043345411[151] = 0.0;
   out_5001088794043345411[152] = 1.0;
   out_5001088794043345411[153] = 0.0;
   out_5001088794043345411[154] = 0.0;
   out_5001088794043345411[155] = 0.0;
   out_5001088794043345411[156] = 0.0;
   out_5001088794043345411[157] = 0.0;
   out_5001088794043345411[158] = 0.0;
   out_5001088794043345411[159] = 0.0;
   out_5001088794043345411[160] = 0.0;
   out_5001088794043345411[161] = 0.0;
   out_5001088794043345411[162] = 0.0;
   out_5001088794043345411[163] = 0.0;
   out_5001088794043345411[164] = 0.0;
   out_5001088794043345411[165] = 0.0;
   out_5001088794043345411[166] = 0.0;
   out_5001088794043345411[167] = 0.0;
   out_5001088794043345411[168] = 0.0;
   out_5001088794043345411[169] = 0.0;
   out_5001088794043345411[170] = 0.0;
   out_5001088794043345411[171] = 1.0;
   out_5001088794043345411[172] = 0.0;
   out_5001088794043345411[173] = 0.0;
   out_5001088794043345411[174] = 0.0;
   out_5001088794043345411[175] = 0.0;
   out_5001088794043345411[176] = 0.0;
   out_5001088794043345411[177] = 0.0;
   out_5001088794043345411[178] = 0.0;
   out_5001088794043345411[179] = 0.0;
   out_5001088794043345411[180] = 0.0;
   out_5001088794043345411[181] = 0.0;
   out_5001088794043345411[182] = 0.0;
   out_5001088794043345411[183] = 0.0;
   out_5001088794043345411[184] = 0.0;
   out_5001088794043345411[185] = 0.0;
   out_5001088794043345411[186] = 0.0;
   out_5001088794043345411[187] = 0.0;
   out_5001088794043345411[188] = 0.0;
   out_5001088794043345411[189] = 0.0;
   out_5001088794043345411[190] = 1.0;
   out_5001088794043345411[191] = 0.0;
   out_5001088794043345411[192] = 0.0;
   out_5001088794043345411[193] = 0.0;
   out_5001088794043345411[194] = 0.0;
   out_5001088794043345411[195] = 0.0;
   out_5001088794043345411[196] = 0.0;
   out_5001088794043345411[197] = 0.0;
   out_5001088794043345411[198] = 0.0;
   out_5001088794043345411[199] = 0.0;
   out_5001088794043345411[200] = 0.0;
   out_5001088794043345411[201] = 0.0;
   out_5001088794043345411[202] = 0.0;
   out_5001088794043345411[203] = 0.0;
   out_5001088794043345411[204] = 0.0;
   out_5001088794043345411[205] = 0.0;
   out_5001088794043345411[206] = 0.0;
   out_5001088794043345411[207] = 0.0;
   out_5001088794043345411[208] = 0.0;
   out_5001088794043345411[209] = 1.0;
   out_5001088794043345411[210] = 0.0;
   out_5001088794043345411[211] = 0.0;
   out_5001088794043345411[212] = 0.0;
   out_5001088794043345411[213] = 0.0;
   out_5001088794043345411[214] = 0.0;
   out_5001088794043345411[215] = 0.0;
   out_5001088794043345411[216] = 0.0;
   out_5001088794043345411[217] = 0.0;
   out_5001088794043345411[218] = 0.0;
   out_5001088794043345411[219] = 0.0;
   out_5001088794043345411[220] = 0.0;
   out_5001088794043345411[221] = 0.0;
   out_5001088794043345411[222] = 0.0;
   out_5001088794043345411[223] = 0.0;
   out_5001088794043345411[224] = 0.0;
   out_5001088794043345411[225] = 0.0;
   out_5001088794043345411[226] = 0.0;
   out_5001088794043345411[227] = 0.0;
   out_5001088794043345411[228] = 1.0;
   out_5001088794043345411[229] = 0.0;
   out_5001088794043345411[230] = 0.0;
   out_5001088794043345411[231] = 0.0;
   out_5001088794043345411[232] = 0.0;
   out_5001088794043345411[233] = 0.0;
   out_5001088794043345411[234] = 0.0;
   out_5001088794043345411[235] = 0.0;
   out_5001088794043345411[236] = 0.0;
   out_5001088794043345411[237] = 0.0;
   out_5001088794043345411[238] = 0.0;
   out_5001088794043345411[239] = 0.0;
   out_5001088794043345411[240] = 0.0;
   out_5001088794043345411[241] = 0.0;
   out_5001088794043345411[242] = 0.0;
   out_5001088794043345411[243] = 0.0;
   out_5001088794043345411[244] = 0.0;
   out_5001088794043345411[245] = 0.0;
   out_5001088794043345411[246] = 0.0;
   out_5001088794043345411[247] = 1.0;
   out_5001088794043345411[248] = 0.0;
   out_5001088794043345411[249] = 0.0;
   out_5001088794043345411[250] = 0.0;
   out_5001088794043345411[251] = 0.0;
   out_5001088794043345411[252] = 0.0;
   out_5001088794043345411[253] = 0.0;
   out_5001088794043345411[254] = 0.0;
   out_5001088794043345411[255] = 0.0;
   out_5001088794043345411[256] = 0.0;
   out_5001088794043345411[257] = 0.0;
   out_5001088794043345411[258] = 0.0;
   out_5001088794043345411[259] = 0.0;
   out_5001088794043345411[260] = 0.0;
   out_5001088794043345411[261] = 0.0;
   out_5001088794043345411[262] = 0.0;
   out_5001088794043345411[263] = 0.0;
   out_5001088794043345411[264] = 0.0;
   out_5001088794043345411[265] = 0.0;
   out_5001088794043345411[266] = 1.0;
   out_5001088794043345411[267] = 0.0;
   out_5001088794043345411[268] = 0.0;
   out_5001088794043345411[269] = 0.0;
   out_5001088794043345411[270] = 0.0;
   out_5001088794043345411[271] = 0.0;
   out_5001088794043345411[272] = 0.0;
   out_5001088794043345411[273] = 0.0;
   out_5001088794043345411[274] = 0.0;
   out_5001088794043345411[275] = 0.0;
   out_5001088794043345411[276] = 0.0;
   out_5001088794043345411[277] = 0.0;
   out_5001088794043345411[278] = 0.0;
   out_5001088794043345411[279] = 0.0;
   out_5001088794043345411[280] = 0.0;
   out_5001088794043345411[281] = 0.0;
   out_5001088794043345411[282] = 0.0;
   out_5001088794043345411[283] = 0.0;
   out_5001088794043345411[284] = 0.0;
   out_5001088794043345411[285] = 1.0;
   out_5001088794043345411[286] = 0.0;
   out_5001088794043345411[287] = 0.0;
   out_5001088794043345411[288] = 0.0;
   out_5001088794043345411[289] = 0.0;
   out_5001088794043345411[290] = 0.0;
   out_5001088794043345411[291] = 0.0;
   out_5001088794043345411[292] = 0.0;
   out_5001088794043345411[293] = 0.0;
   out_5001088794043345411[294] = 0.0;
   out_5001088794043345411[295] = 0.0;
   out_5001088794043345411[296] = 0.0;
   out_5001088794043345411[297] = 0.0;
   out_5001088794043345411[298] = 0.0;
   out_5001088794043345411[299] = 0.0;
   out_5001088794043345411[300] = 0.0;
   out_5001088794043345411[301] = 0.0;
   out_5001088794043345411[302] = 0.0;
   out_5001088794043345411[303] = 0.0;
   out_5001088794043345411[304] = 1.0;
   out_5001088794043345411[305] = 0.0;
   out_5001088794043345411[306] = 0.0;
   out_5001088794043345411[307] = 0.0;
   out_5001088794043345411[308] = 0.0;
   out_5001088794043345411[309] = 0.0;
   out_5001088794043345411[310] = 0.0;
   out_5001088794043345411[311] = 0.0;
   out_5001088794043345411[312] = 0.0;
   out_5001088794043345411[313] = 0.0;
   out_5001088794043345411[314] = 0.0;
   out_5001088794043345411[315] = 0.0;
   out_5001088794043345411[316] = 0.0;
   out_5001088794043345411[317] = 0.0;
   out_5001088794043345411[318] = 0.0;
   out_5001088794043345411[319] = 0.0;
   out_5001088794043345411[320] = 0.0;
   out_5001088794043345411[321] = 0.0;
   out_5001088794043345411[322] = 0.0;
   out_5001088794043345411[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4226611858950467630) {
   out_4226611858950467630[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4226611858950467630[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4226611858950467630[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4226611858950467630[3] = dt*state[12] + state[3];
   out_4226611858950467630[4] = dt*state[13] + state[4];
   out_4226611858950467630[5] = dt*state[14] + state[5];
   out_4226611858950467630[6] = state[6];
   out_4226611858950467630[7] = state[7];
   out_4226611858950467630[8] = state[8];
   out_4226611858950467630[9] = state[9];
   out_4226611858950467630[10] = state[10];
   out_4226611858950467630[11] = state[11];
   out_4226611858950467630[12] = state[12];
   out_4226611858950467630[13] = state[13];
   out_4226611858950467630[14] = state[14];
   out_4226611858950467630[15] = state[15];
   out_4226611858950467630[16] = state[16];
   out_4226611858950467630[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4996148115832221044) {
   out_4996148115832221044[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4996148115832221044[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4996148115832221044[2] = 0;
   out_4996148115832221044[3] = 0;
   out_4996148115832221044[4] = 0;
   out_4996148115832221044[5] = 0;
   out_4996148115832221044[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4996148115832221044[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4996148115832221044[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4996148115832221044[9] = 0;
   out_4996148115832221044[10] = 0;
   out_4996148115832221044[11] = 0;
   out_4996148115832221044[12] = 0;
   out_4996148115832221044[13] = 0;
   out_4996148115832221044[14] = 0;
   out_4996148115832221044[15] = 0;
   out_4996148115832221044[16] = 0;
   out_4996148115832221044[17] = 0;
   out_4996148115832221044[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4996148115832221044[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4996148115832221044[20] = 0;
   out_4996148115832221044[21] = 0;
   out_4996148115832221044[22] = 0;
   out_4996148115832221044[23] = 0;
   out_4996148115832221044[24] = 0;
   out_4996148115832221044[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4996148115832221044[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4996148115832221044[27] = 0;
   out_4996148115832221044[28] = 0;
   out_4996148115832221044[29] = 0;
   out_4996148115832221044[30] = 0;
   out_4996148115832221044[31] = 0;
   out_4996148115832221044[32] = 0;
   out_4996148115832221044[33] = 0;
   out_4996148115832221044[34] = 0;
   out_4996148115832221044[35] = 0;
   out_4996148115832221044[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4996148115832221044[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4996148115832221044[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4996148115832221044[39] = 0;
   out_4996148115832221044[40] = 0;
   out_4996148115832221044[41] = 0;
   out_4996148115832221044[42] = 0;
   out_4996148115832221044[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4996148115832221044[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4996148115832221044[45] = 0;
   out_4996148115832221044[46] = 0;
   out_4996148115832221044[47] = 0;
   out_4996148115832221044[48] = 0;
   out_4996148115832221044[49] = 0;
   out_4996148115832221044[50] = 0;
   out_4996148115832221044[51] = 0;
   out_4996148115832221044[52] = 0;
   out_4996148115832221044[53] = 0;
   out_4996148115832221044[54] = 0;
   out_4996148115832221044[55] = 0;
   out_4996148115832221044[56] = 0;
   out_4996148115832221044[57] = 1;
   out_4996148115832221044[58] = 0;
   out_4996148115832221044[59] = 0;
   out_4996148115832221044[60] = 0;
   out_4996148115832221044[61] = 0;
   out_4996148115832221044[62] = 0;
   out_4996148115832221044[63] = 0;
   out_4996148115832221044[64] = 0;
   out_4996148115832221044[65] = 0;
   out_4996148115832221044[66] = dt;
   out_4996148115832221044[67] = 0;
   out_4996148115832221044[68] = 0;
   out_4996148115832221044[69] = 0;
   out_4996148115832221044[70] = 0;
   out_4996148115832221044[71] = 0;
   out_4996148115832221044[72] = 0;
   out_4996148115832221044[73] = 0;
   out_4996148115832221044[74] = 0;
   out_4996148115832221044[75] = 0;
   out_4996148115832221044[76] = 1;
   out_4996148115832221044[77] = 0;
   out_4996148115832221044[78] = 0;
   out_4996148115832221044[79] = 0;
   out_4996148115832221044[80] = 0;
   out_4996148115832221044[81] = 0;
   out_4996148115832221044[82] = 0;
   out_4996148115832221044[83] = 0;
   out_4996148115832221044[84] = 0;
   out_4996148115832221044[85] = dt;
   out_4996148115832221044[86] = 0;
   out_4996148115832221044[87] = 0;
   out_4996148115832221044[88] = 0;
   out_4996148115832221044[89] = 0;
   out_4996148115832221044[90] = 0;
   out_4996148115832221044[91] = 0;
   out_4996148115832221044[92] = 0;
   out_4996148115832221044[93] = 0;
   out_4996148115832221044[94] = 0;
   out_4996148115832221044[95] = 1;
   out_4996148115832221044[96] = 0;
   out_4996148115832221044[97] = 0;
   out_4996148115832221044[98] = 0;
   out_4996148115832221044[99] = 0;
   out_4996148115832221044[100] = 0;
   out_4996148115832221044[101] = 0;
   out_4996148115832221044[102] = 0;
   out_4996148115832221044[103] = 0;
   out_4996148115832221044[104] = dt;
   out_4996148115832221044[105] = 0;
   out_4996148115832221044[106] = 0;
   out_4996148115832221044[107] = 0;
   out_4996148115832221044[108] = 0;
   out_4996148115832221044[109] = 0;
   out_4996148115832221044[110] = 0;
   out_4996148115832221044[111] = 0;
   out_4996148115832221044[112] = 0;
   out_4996148115832221044[113] = 0;
   out_4996148115832221044[114] = 1;
   out_4996148115832221044[115] = 0;
   out_4996148115832221044[116] = 0;
   out_4996148115832221044[117] = 0;
   out_4996148115832221044[118] = 0;
   out_4996148115832221044[119] = 0;
   out_4996148115832221044[120] = 0;
   out_4996148115832221044[121] = 0;
   out_4996148115832221044[122] = 0;
   out_4996148115832221044[123] = 0;
   out_4996148115832221044[124] = 0;
   out_4996148115832221044[125] = 0;
   out_4996148115832221044[126] = 0;
   out_4996148115832221044[127] = 0;
   out_4996148115832221044[128] = 0;
   out_4996148115832221044[129] = 0;
   out_4996148115832221044[130] = 0;
   out_4996148115832221044[131] = 0;
   out_4996148115832221044[132] = 0;
   out_4996148115832221044[133] = 1;
   out_4996148115832221044[134] = 0;
   out_4996148115832221044[135] = 0;
   out_4996148115832221044[136] = 0;
   out_4996148115832221044[137] = 0;
   out_4996148115832221044[138] = 0;
   out_4996148115832221044[139] = 0;
   out_4996148115832221044[140] = 0;
   out_4996148115832221044[141] = 0;
   out_4996148115832221044[142] = 0;
   out_4996148115832221044[143] = 0;
   out_4996148115832221044[144] = 0;
   out_4996148115832221044[145] = 0;
   out_4996148115832221044[146] = 0;
   out_4996148115832221044[147] = 0;
   out_4996148115832221044[148] = 0;
   out_4996148115832221044[149] = 0;
   out_4996148115832221044[150] = 0;
   out_4996148115832221044[151] = 0;
   out_4996148115832221044[152] = 1;
   out_4996148115832221044[153] = 0;
   out_4996148115832221044[154] = 0;
   out_4996148115832221044[155] = 0;
   out_4996148115832221044[156] = 0;
   out_4996148115832221044[157] = 0;
   out_4996148115832221044[158] = 0;
   out_4996148115832221044[159] = 0;
   out_4996148115832221044[160] = 0;
   out_4996148115832221044[161] = 0;
   out_4996148115832221044[162] = 0;
   out_4996148115832221044[163] = 0;
   out_4996148115832221044[164] = 0;
   out_4996148115832221044[165] = 0;
   out_4996148115832221044[166] = 0;
   out_4996148115832221044[167] = 0;
   out_4996148115832221044[168] = 0;
   out_4996148115832221044[169] = 0;
   out_4996148115832221044[170] = 0;
   out_4996148115832221044[171] = 1;
   out_4996148115832221044[172] = 0;
   out_4996148115832221044[173] = 0;
   out_4996148115832221044[174] = 0;
   out_4996148115832221044[175] = 0;
   out_4996148115832221044[176] = 0;
   out_4996148115832221044[177] = 0;
   out_4996148115832221044[178] = 0;
   out_4996148115832221044[179] = 0;
   out_4996148115832221044[180] = 0;
   out_4996148115832221044[181] = 0;
   out_4996148115832221044[182] = 0;
   out_4996148115832221044[183] = 0;
   out_4996148115832221044[184] = 0;
   out_4996148115832221044[185] = 0;
   out_4996148115832221044[186] = 0;
   out_4996148115832221044[187] = 0;
   out_4996148115832221044[188] = 0;
   out_4996148115832221044[189] = 0;
   out_4996148115832221044[190] = 1;
   out_4996148115832221044[191] = 0;
   out_4996148115832221044[192] = 0;
   out_4996148115832221044[193] = 0;
   out_4996148115832221044[194] = 0;
   out_4996148115832221044[195] = 0;
   out_4996148115832221044[196] = 0;
   out_4996148115832221044[197] = 0;
   out_4996148115832221044[198] = 0;
   out_4996148115832221044[199] = 0;
   out_4996148115832221044[200] = 0;
   out_4996148115832221044[201] = 0;
   out_4996148115832221044[202] = 0;
   out_4996148115832221044[203] = 0;
   out_4996148115832221044[204] = 0;
   out_4996148115832221044[205] = 0;
   out_4996148115832221044[206] = 0;
   out_4996148115832221044[207] = 0;
   out_4996148115832221044[208] = 0;
   out_4996148115832221044[209] = 1;
   out_4996148115832221044[210] = 0;
   out_4996148115832221044[211] = 0;
   out_4996148115832221044[212] = 0;
   out_4996148115832221044[213] = 0;
   out_4996148115832221044[214] = 0;
   out_4996148115832221044[215] = 0;
   out_4996148115832221044[216] = 0;
   out_4996148115832221044[217] = 0;
   out_4996148115832221044[218] = 0;
   out_4996148115832221044[219] = 0;
   out_4996148115832221044[220] = 0;
   out_4996148115832221044[221] = 0;
   out_4996148115832221044[222] = 0;
   out_4996148115832221044[223] = 0;
   out_4996148115832221044[224] = 0;
   out_4996148115832221044[225] = 0;
   out_4996148115832221044[226] = 0;
   out_4996148115832221044[227] = 0;
   out_4996148115832221044[228] = 1;
   out_4996148115832221044[229] = 0;
   out_4996148115832221044[230] = 0;
   out_4996148115832221044[231] = 0;
   out_4996148115832221044[232] = 0;
   out_4996148115832221044[233] = 0;
   out_4996148115832221044[234] = 0;
   out_4996148115832221044[235] = 0;
   out_4996148115832221044[236] = 0;
   out_4996148115832221044[237] = 0;
   out_4996148115832221044[238] = 0;
   out_4996148115832221044[239] = 0;
   out_4996148115832221044[240] = 0;
   out_4996148115832221044[241] = 0;
   out_4996148115832221044[242] = 0;
   out_4996148115832221044[243] = 0;
   out_4996148115832221044[244] = 0;
   out_4996148115832221044[245] = 0;
   out_4996148115832221044[246] = 0;
   out_4996148115832221044[247] = 1;
   out_4996148115832221044[248] = 0;
   out_4996148115832221044[249] = 0;
   out_4996148115832221044[250] = 0;
   out_4996148115832221044[251] = 0;
   out_4996148115832221044[252] = 0;
   out_4996148115832221044[253] = 0;
   out_4996148115832221044[254] = 0;
   out_4996148115832221044[255] = 0;
   out_4996148115832221044[256] = 0;
   out_4996148115832221044[257] = 0;
   out_4996148115832221044[258] = 0;
   out_4996148115832221044[259] = 0;
   out_4996148115832221044[260] = 0;
   out_4996148115832221044[261] = 0;
   out_4996148115832221044[262] = 0;
   out_4996148115832221044[263] = 0;
   out_4996148115832221044[264] = 0;
   out_4996148115832221044[265] = 0;
   out_4996148115832221044[266] = 1;
   out_4996148115832221044[267] = 0;
   out_4996148115832221044[268] = 0;
   out_4996148115832221044[269] = 0;
   out_4996148115832221044[270] = 0;
   out_4996148115832221044[271] = 0;
   out_4996148115832221044[272] = 0;
   out_4996148115832221044[273] = 0;
   out_4996148115832221044[274] = 0;
   out_4996148115832221044[275] = 0;
   out_4996148115832221044[276] = 0;
   out_4996148115832221044[277] = 0;
   out_4996148115832221044[278] = 0;
   out_4996148115832221044[279] = 0;
   out_4996148115832221044[280] = 0;
   out_4996148115832221044[281] = 0;
   out_4996148115832221044[282] = 0;
   out_4996148115832221044[283] = 0;
   out_4996148115832221044[284] = 0;
   out_4996148115832221044[285] = 1;
   out_4996148115832221044[286] = 0;
   out_4996148115832221044[287] = 0;
   out_4996148115832221044[288] = 0;
   out_4996148115832221044[289] = 0;
   out_4996148115832221044[290] = 0;
   out_4996148115832221044[291] = 0;
   out_4996148115832221044[292] = 0;
   out_4996148115832221044[293] = 0;
   out_4996148115832221044[294] = 0;
   out_4996148115832221044[295] = 0;
   out_4996148115832221044[296] = 0;
   out_4996148115832221044[297] = 0;
   out_4996148115832221044[298] = 0;
   out_4996148115832221044[299] = 0;
   out_4996148115832221044[300] = 0;
   out_4996148115832221044[301] = 0;
   out_4996148115832221044[302] = 0;
   out_4996148115832221044[303] = 0;
   out_4996148115832221044[304] = 1;
   out_4996148115832221044[305] = 0;
   out_4996148115832221044[306] = 0;
   out_4996148115832221044[307] = 0;
   out_4996148115832221044[308] = 0;
   out_4996148115832221044[309] = 0;
   out_4996148115832221044[310] = 0;
   out_4996148115832221044[311] = 0;
   out_4996148115832221044[312] = 0;
   out_4996148115832221044[313] = 0;
   out_4996148115832221044[314] = 0;
   out_4996148115832221044[315] = 0;
   out_4996148115832221044[316] = 0;
   out_4996148115832221044[317] = 0;
   out_4996148115832221044[318] = 0;
   out_4996148115832221044[319] = 0;
   out_4996148115832221044[320] = 0;
   out_4996148115832221044[321] = 0;
   out_4996148115832221044[322] = 0;
   out_4996148115832221044[323] = 1;
}
void h_4(double *state, double *unused, double *out_6816205684103790943) {
   out_6816205684103790943[0] = state[6] + state[9];
   out_6816205684103790943[1] = state[7] + state[10];
   out_6816205684103790943[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8293136894627125470) {
   out_8293136894627125470[0] = 0;
   out_8293136894627125470[1] = 0;
   out_8293136894627125470[2] = 0;
   out_8293136894627125470[3] = 0;
   out_8293136894627125470[4] = 0;
   out_8293136894627125470[5] = 0;
   out_8293136894627125470[6] = 1;
   out_8293136894627125470[7] = 0;
   out_8293136894627125470[8] = 0;
   out_8293136894627125470[9] = 1;
   out_8293136894627125470[10] = 0;
   out_8293136894627125470[11] = 0;
   out_8293136894627125470[12] = 0;
   out_8293136894627125470[13] = 0;
   out_8293136894627125470[14] = 0;
   out_8293136894627125470[15] = 0;
   out_8293136894627125470[16] = 0;
   out_8293136894627125470[17] = 0;
   out_8293136894627125470[18] = 0;
   out_8293136894627125470[19] = 0;
   out_8293136894627125470[20] = 0;
   out_8293136894627125470[21] = 0;
   out_8293136894627125470[22] = 0;
   out_8293136894627125470[23] = 0;
   out_8293136894627125470[24] = 0;
   out_8293136894627125470[25] = 1;
   out_8293136894627125470[26] = 0;
   out_8293136894627125470[27] = 0;
   out_8293136894627125470[28] = 1;
   out_8293136894627125470[29] = 0;
   out_8293136894627125470[30] = 0;
   out_8293136894627125470[31] = 0;
   out_8293136894627125470[32] = 0;
   out_8293136894627125470[33] = 0;
   out_8293136894627125470[34] = 0;
   out_8293136894627125470[35] = 0;
   out_8293136894627125470[36] = 0;
   out_8293136894627125470[37] = 0;
   out_8293136894627125470[38] = 0;
   out_8293136894627125470[39] = 0;
   out_8293136894627125470[40] = 0;
   out_8293136894627125470[41] = 0;
   out_8293136894627125470[42] = 0;
   out_8293136894627125470[43] = 0;
   out_8293136894627125470[44] = 1;
   out_8293136894627125470[45] = 0;
   out_8293136894627125470[46] = 0;
   out_8293136894627125470[47] = 1;
   out_8293136894627125470[48] = 0;
   out_8293136894627125470[49] = 0;
   out_8293136894627125470[50] = 0;
   out_8293136894627125470[51] = 0;
   out_8293136894627125470[52] = 0;
   out_8293136894627125470[53] = 0;
}
void h_10(double *state, double *unused, double *out_362703593356291702) {
   out_362703593356291702[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_362703593356291702[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_362703593356291702[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1155939052963459326) {
   out_1155939052963459326[0] = 0;
   out_1155939052963459326[1] = 9.8100000000000005*cos(state[1]);
   out_1155939052963459326[2] = 0;
   out_1155939052963459326[3] = 0;
   out_1155939052963459326[4] = -state[8];
   out_1155939052963459326[5] = state[7];
   out_1155939052963459326[6] = 0;
   out_1155939052963459326[7] = state[5];
   out_1155939052963459326[8] = -state[4];
   out_1155939052963459326[9] = 0;
   out_1155939052963459326[10] = 0;
   out_1155939052963459326[11] = 0;
   out_1155939052963459326[12] = 1;
   out_1155939052963459326[13] = 0;
   out_1155939052963459326[14] = 0;
   out_1155939052963459326[15] = 1;
   out_1155939052963459326[16] = 0;
   out_1155939052963459326[17] = 0;
   out_1155939052963459326[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1155939052963459326[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1155939052963459326[20] = 0;
   out_1155939052963459326[21] = state[8];
   out_1155939052963459326[22] = 0;
   out_1155939052963459326[23] = -state[6];
   out_1155939052963459326[24] = -state[5];
   out_1155939052963459326[25] = 0;
   out_1155939052963459326[26] = state[3];
   out_1155939052963459326[27] = 0;
   out_1155939052963459326[28] = 0;
   out_1155939052963459326[29] = 0;
   out_1155939052963459326[30] = 0;
   out_1155939052963459326[31] = 1;
   out_1155939052963459326[32] = 0;
   out_1155939052963459326[33] = 0;
   out_1155939052963459326[34] = 1;
   out_1155939052963459326[35] = 0;
   out_1155939052963459326[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1155939052963459326[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1155939052963459326[38] = 0;
   out_1155939052963459326[39] = -state[7];
   out_1155939052963459326[40] = state[6];
   out_1155939052963459326[41] = 0;
   out_1155939052963459326[42] = state[4];
   out_1155939052963459326[43] = -state[3];
   out_1155939052963459326[44] = 0;
   out_1155939052963459326[45] = 0;
   out_1155939052963459326[46] = 0;
   out_1155939052963459326[47] = 0;
   out_1155939052963459326[48] = 0;
   out_1155939052963459326[49] = 0;
   out_1155939052963459326[50] = 1;
   out_1155939052963459326[51] = 0;
   out_1155939052963459326[52] = 0;
   out_1155939052963459326[53] = 1;
}
void h_13(double *state, double *unused, double *out_329330036735086444) {
   out_329330036735086444[0] = state[3];
   out_329330036735086444[1] = state[4];
   out_329330036735086444[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5080863069294792669) {
   out_5080863069294792669[0] = 0;
   out_5080863069294792669[1] = 0;
   out_5080863069294792669[2] = 0;
   out_5080863069294792669[3] = 1;
   out_5080863069294792669[4] = 0;
   out_5080863069294792669[5] = 0;
   out_5080863069294792669[6] = 0;
   out_5080863069294792669[7] = 0;
   out_5080863069294792669[8] = 0;
   out_5080863069294792669[9] = 0;
   out_5080863069294792669[10] = 0;
   out_5080863069294792669[11] = 0;
   out_5080863069294792669[12] = 0;
   out_5080863069294792669[13] = 0;
   out_5080863069294792669[14] = 0;
   out_5080863069294792669[15] = 0;
   out_5080863069294792669[16] = 0;
   out_5080863069294792669[17] = 0;
   out_5080863069294792669[18] = 0;
   out_5080863069294792669[19] = 0;
   out_5080863069294792669[20] = 0;
   out_5080863069294792669[21] = 0;
   out_5080863069294792669[22] = 1;
   out_5080863069294792669[23] = 0;
   out_5080863069294792669[24] = 0;
   out_5080863069294792669[25] = 0;
   out_5080863069294792669[26] = 0;
   out_5080863069294792669[27] = 0;
   out_5080863069294792669[28] = 0;
   out_5080863069294792669[29] = 0;
   out_5080863069294792669[30] = 0;
   out_5080863069294792669[31] = 0;
   out_5080863069294792669[32] = 0;
   out_5080863069294792669[33] = 0;
   out_5080863069294792669[34] = 0;
   out_5080863069294792669[35] = 0;
   out_5080863069294792669[36] = 0;
   out_5080863069294792669[37] = 0;
   out_5080863069294792669[38] = 0;
   out_5080863069294792669[39] = 0;
   out_5080863069294792669[40] = 0;
   out_5080863069294792669[41] = 1;
   out_5080863069294792669[42] = 0;
   out_5080863069294792669[43] = 0;
   out_5080863069294792669[44] = 0;
   out_5080863069294792669[45] = 0;
   out_5080863069294792669[46] = 0;
   out_5080863069294792669[47] = 0;
   out_5080863069294792669[48] = 0;
   out_5080863069294792669[49] = 0;
   out_5080863069294792669[50] = 0;
   out_5080863069294792669[51] = 0;
   out_5080863069294792669[52] = 0;
   out_5080863069294792669[53] = 0;
}
void h_14(double *state, double *unused, double *out_286615474515775714) {
   out_286615474515775714[0] = state[6];
   out_286615474515775714[1] = state[7];
   out_286615474515775714[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4329896038287640941) {
   out_4329896038287640941[0] = 0;
   out_4329896038287640941[1] = 0;
   out_4329896038287640941[2] = 0;
   out_4329896038287640941[3] = 0;
   out_4329896038287640941[4] = 0;
   out_4329896038287640941[5] = 0;
   out_4329896038287640941[6] = 1;
   out_4329896038287640941[7] = 0;
   out_4329896038287640941[8] = 0;
   out_4329896038287640941[9] = 0;
   out_4329896038287640941[10] = 0;
   out_4329896038287640941[11] = 0;
   out_4329896038287640941[12] = 0;
   out_4329896038287640941[13] = 0;
   out_4329896038287640941[14] = 0;
   out_4329896038287640941[15] = 0;
   out_4329896038287640941[16] = 0;
   out_4329896038287640941[17] = 0;
   out_4329896038287640941[18] = 0;
   out_4329896038287640941[19] = 0;
   out_4329896038287640941[20] = 0;
   out_4329896038287640941[21] = 0;
   out_4329896038287640941[22] = 0;
   out_4329896038287640941[23] = 0;
   out_4329896038287640941[24] = 0;
   out_4329896038287640941[25] = 1;
   out_4329896038287640941[26] = 0;
   out_4329896038287640941[27] = 0;
   out_4329896038287640941[28] = 0;
   out_4329896038287640941[29] = 0;
   out_4329896038287640941[30] = 0;
   out_4329896038287640941[31] = 0;
   out_4329896038287640941[32] = 0;
   out_4329896038287640941[33] = 0;
   out_4329896038287640941[34] = 0;
   out_4329896038287640941[35] = 0;
   out_4329896038287640941[36] = 0;
   out_4329896038287640941[37] = 0;
   out_4329896038287640941[38] = 0;
   out_4329896038287640941[39] = 0;
   out_4329896038287640941[40] = 0;
   out_4329896038287640941[41] = 0;
   out_4329896038287640941[42] = 0;
   out_4329896038287640941[43] = 0;
   out_4329896038287640941[44] = 1;
   out_4329896038287640941[45] = 0;
   out_4329896038287640941[46] = 0;
   out_4329896038287640941[47] = 0;
   out_4329896038287640941[48] = 0;
   out_4329896038287640941[49] = 0;
   out_4329896038287640941[50] = 0;
   out_4329896038287640941[51] = 0;
   out_4329896038287640941[52] = 0;
   out_4329896038287640941[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_512891280250969763) {
  err_fun(nom_x, delta_x, out_512891280250969763);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1091641088243950928) {
  inv_err_fun(nom_x, true_x, out_1091641088243950928);
}
void pose_H_mod_fun(double *state, double *out_5001088794043345411) {
  H_mod_fun(state, out_5001088794043345411);
}
void pose_f_fun(double *state, double dt, double *out_4226611858950467630) {
  f_fun(state,  dt, out_4226611858950467630);
}
void pose_F_fun(double *state, double dt, double *out_4996148115832221044) {
  F_fun(state,  dt, out_4996148115832221044);
}
void pose_h_4(double *state, double *unused, double *out_6816205684103790943) {
  h_4(state, unused, out_6816205684103790943);
}
void pose_H_4(double *state, double *unused, double *out_8293136894627125470) {
  H_4(state, unused, out_8293136894627125470);
}
void pose_h_10(double *state, double *unused, double *out_362703593356291702) {
  h_10(state, unused, out_362703593356291702);
}
void pose_H_10(double *state, double *unused, double *out_1155939052963459326) {
  H_10(state, unused, out_1155939052963459326);
}
void pose_h_13(double *state, double *unused, double *out_329330036735086444) {
  h_13(state, unused, out_329330036735086444);
}
void pose_H_13(double *state, double *unused, double *out_5080863069294792669) {
  H_13(state, unused, out_5080863069294792669);
}
void pose_h_14(double *state, double *unused, double *out_286615474515775714) {
  h_14(state, unused, out_286615474515775714);
}
void pose_H_14(double *state, double *unused, double *out_4329896038287640941) {
  H_14(state, unused, out_4329896038287640941);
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
