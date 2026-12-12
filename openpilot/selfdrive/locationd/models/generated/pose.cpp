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
void err_fun(double *nom_x, double *delta_x, double *out_922193101067285530) {
   out_922193101067285530[0] = delta_x[0] + nom_x[0];
   out_922193101067285530[1] = delta_x[1] + nom_x[1];
   out_922193101067285530[2] = delta_x[2] + nom_x[2];
   out_922193101067285530[3] = delta_x[3] + nom_x[3];
   out_922193101067285530[4] = delta_x[4] + nom_x[4];
   out_922193101067285530[5] = delta_x[5] + nom_x[5];
   out_922193101067285530[6] = delta_x[6] + nom_x[6];
   out_922193101067285530[7] = delta_x[7] + nom_x[7];
   out_922193101067285530[8] = delta_x[8] + nom_x[8];
   out_922193101067285530[9] = delta_x[9] + nom_x[9];
   out_922193101067285530[10] = delta_x[10] + nom_x[10];
   out_922193101067285530[11] = delta_x[11] + nom_x[11];
   out_922193101067285530[12] = delta_x[12] + nom_x[12];
   out_922193101067285530[13] = delta_x[13] + nom_x[13];
   out_922193101067285530[14] = delta_x[14] + nom_x[14];
   out_922193101067285530[15] = delta_x[15] + nom_x[15];
   out_922193101067285530[16] = delta_x[16] + nom_x[16];
   out_922193101067285530[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8425682793220300044) {
   out_8425682793220300044[0] = -nom_x[0] + true_x[0];
   out_8425682793220300044[1] = -nom_x[1] + true_x[1];
   out_8425682793220300044[2] = -nom_x[2] + true_x[2];
   out_8425682793220300044[3] = -nom_x[3] + true_x[3];
   out_8425682793220300044[4] = -nom_x[4] + true_x[4];
   out_8425682793220300044[5] = -nom_x[5] + true_x[5];
   out_8425682793220300044[6] = -nom_x[6] + true_x[6];
   out_8425682793220300044[7] = -nom_x[7] + true_x[7];
   out_8425682793220300044[8] = -nom_x[8] + true_x[8];
   out_8425682793220300044[9] = -nom_x[9] + true_x[9];
   out_8425682793220300044[10] = -nom_x[10] + true_x[10];
   out_8425682793220300044[11] = -nom_x[11] + true_x[11];
   out_8425682793220300044[12] = -nom_x[12] + true_x[12];
   out_8425682793220300044[13] = -nom_x[13] + true_x[13];
   out_8425682793220300044[14] = -nom_x[14] + true_x[14];
   out_8425682793220300044[15] = -nom_x[15] + true_x[15];
   out_8425682793220300044[16] = -nom_x[16] + true_x[16];
   out_8425682793220300044[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2030103927602867870) {
   out_2030103927602867870[0] = 1.0;
   out_2030103927602867870[1] = 0.0;
   out_2030103927602867870[2] = 0.0;
   out_2030103927602867870[3] = 0.0;
   out_2030103927602867870[4] = 0.0;
   out_2030103927602867870[5] = 0.0;
   out_2030103927602867870[6] = 0.0;
   out_2030103927602867870[7] = 0.0;
   out_2030103927602867870[8] = 0.0;
   out_2030103927602867870[9] = 0.0;
   out_2030103927602867870[10] = 0.0;
   out_2030103927602867870[11] = 0.0;
   out_2030103927602867870[12] = 0.0;
   out_2030103927602867870[13] = 0.0;
   out_2030103927602867870[14] = 0.0;
   out_2030103927602867870[15] = 0.0;
   out_2030103927602867870[16] = 0.0;
   out_2030103927602867870[17] = 0.0;
   out_2030103927602867870[18] = 0.0;
   out_2030103927602867870[19] = 1.0;
   out_2030103927602867870[20] = 0.0;
   out_2030103927602867870[21] = 0.0;
   out_2030103927602867870[22] = 0.0;
   out_2030103927602867870[23] = 0.0;
   out_2030103927602867870[24] = 0.0;
   out_2030103927602867870[25] = 0.0;
   out_2030103927602867870[26] = 0.0;
   out_2030103927602867870[27] = 0.0;
   out_2030103927602867870[28] = 0.0;
   out_2030103927602867870[29] = 0.0;
   out_2030103927602867870[30] = 0.0;
   out_2030103927602867870[31] = 0.0;
   out_2030103927602867870[32] = 0.0;
   out_2030103927602867870[33] = 0.0;
   out_2030103927602867870[34] = 0.0;
   out_2030103927602867870[35] = 0.0;
   out_2030103927602867870[36] = 0.0;
   out_2030103927602867870[37] = 0.0;
   out_2030103927602867870[38] = 1.0;
   out_2030103927602867870[39] = 0.0;
   out_2030103927602867870[40] = 0.0;
   out_2030103927602867870[41] = 0.0;
   out_2030103927602867870[42] = 0.0;
   out_2030103927602867870[43] = 0.0;
   out_2030103927602867870[44] = 0.0;
   out_2030103927602867870[45] = 0.0;
   out_2030103927602867870[46] = 0.0;
   out_2030103927602867870[47] = 0.0;
   out_2030103927602867870[48] = 0.0;
   out_2030103927602867870[49] = 0.0;
   out_2030103927602867870[50] = 0.0;
   out_2030103927602867870[51] = 0.0;
   out_2030103927602867870[52] = 0.0;
   out_2030103927602867870[53] = 0.0;
   out_2030103927602867870[54] = 0.0;
   out_2030103927602867870[55] = 0.0;
   out_2030103927602867870[56] = 0.0;
   out_2030103927602867870[57] = 1.0;
   out_2030103927602867870[58] = 0.0;
   out_2030103927602867870[59] = 0.0;
   out_2030103927602867870[60] = 0.0;
   out_2030103927602867870[61] = 0.0;
   out_2030103927602867870[62] = 0.0;
   out_2030103927602867870[63] = 0.0;
   out_2030103927602867870[64] = 0.0;
   out_2030103927602867870[65] = 0.0;
   out_2030103927602867870[66] = 0.0;
   out_2030103927602867870[67] = 0.0;
   out_2030103927602867870[68] = 0.0;
   out_2030103927602867870[69] = 0.0;
   out_2030103927602867870[70] = 0.0;
   out_2030103927602867870[71] = 0.0;
   out_2030103927602867870[72] = 0.0;
   out_2030103927602867870[73] = 0.0;
   out_2030103927602867870[74] = 0.0;
   out_2030103927602867870[75] = 0.0;
   out_2030103927602867870[76] = 1.0;
   out_2030103927602867870[77] = 0.0;
   out_2030103927602867870[78] = 0.0;
   out_2030103927602867870[79] = 0.0;
   out_2030103927602867870[80] = 0.0;
   out_2030103927602867870[81] = 0.0;
   out_2030103927602867870[82] = 0.0;
   out_2030103927602867870[83] = 0.0;
   out_2030103927602867870[84] = 0.0;
   out_2030103927602867870[85] = 0.0;
   out_2030103927602867870[86] = 0.0;
   out_2030103927602867870[87] = 0.0;
   out_2030103927602867870[88] = 0.0;
   out_2030103927602867870[89] = 0.0;
   out_2030103927602867870[90] = 0.0;
   out_2030103927602867870[91] = 0.0;
   out_2030103927602867870[92] = 0.0;
   out_2030103927602867870[93] = 0.0;
   out_2030103927602867870[94] = 0.0;
   out_2030103927602867870[95] = 1.0;
   out_2030103927602867870[96] = 0.0;
   out_2030103927602867870[97] = 0.0;
   out_2030103927602867870[98] = 0.0;
   out_2030103927602867870[99] = 0.0;
   out_2030103927602867870[100] = 0.0;
   out_2030103927602867870[101] = 0.0;
   out_2030103927602867870[102] = 0.0;
   out_2030103927602867870[103] = 0.0;
   out_2030103927602867870[104] = 0.0;
   out_2030103927602867870[105] = 0.0;
   out_2030103927602867870[106] = 0.0;
   out_2030103927602867870[107] = 0.0;
   out_2030103927602867870[108] = 0.0;
   out_2030103927602867870[109] = 0.0;
   out_2030103927602867870[110] = 0.0;
   out_2030103927602867870[111] = 0.0;
   out_2030103927602867870[112] = 0.0;
   out_2030103927602867870[113] = 0.0;
   out_2030103927602867870[114] = 1.0;
   out_2030103927602867870[115] = 0.0;
   out_2030103927602867870[116] = 0.0;
   out_2030103927602867870[117] = 0.0;
   out_2030103927602867870[118] = 0.0;
   out_2030103927602867870[119] = 0.0;
   out_2030103927602867870[120] = 0.0;
   out_2030103927602867870[121] = 0.0;
   out_2030103927602867870[122] = 0.0;
   out_2030103927602867870[123] = 0.0;
   out_2030103927602867870[124] = 0.0;
   out_2030103927602867870[125] = 0.0;
   out_2030103927602867870[126] = 0.0;
   out_2030103927602867870[127] = 0.0;
   out_2030103927602867870[128] = 0.0;
   out_2030103927602867870[129] = 0.0;
   out_2030103927602867870[130] = 0.0;
   out_2030103927602867870[131] = 0.0;
   out_2030103927602867870[132] = 0.0;
   out_2030103927602867870[133] = 1.0;
   out_2030103927602867870[134] = 0.0;
   out_2030103927602867870[135] = 0.0;
   out_2030103927602867870[136] = 0.0;
   out_2030103927602867870[137] = 0.0;
   out_2030103927602867870[138] = 0.0;
   out_2030103927602867870[139] = 0.0;
   out_2030103927602867870[140] = 0.0;
   out_2030103927602867870[141] = 0.0;
   out_2030103927602867870[142] = 0.0;
   out_2030103927602867870[143] = 0.0;
   out_2030103927602867870[144] = 0.0;
   out_2030103927602867870[145] = 0.0;
   out_2030103927602867870[146] = 0.0;
   out_2030103927602867870[147] = 0.0;
   out_2030103927602867870[148] = 0.0;
   out_2030103927602867870[149] = 0.0;
   out_2030103927602867870[150] = 0.0;
   out_2030103927602867870[151] = 0.0;
   out_2030103927602867870[152] = 1.0;
   out_2030103927602867870[153] = 0.0;
   out_2030103927602867870[154] = 0.0;
   out_2030103927602867870[155] = 0.0;
   out_2030103927602867870[156] = 0.0;
   out_2030103927602867870[157] = 0.0;
   out_2030103927602867870[158] = 0.0;
   out_2030103927602867870[159] = 0.0;
   out_2030103927602867870[160] = 0.0;
   out_2030103927602867870[161] = 0.0;
   out_2030103927602867870[162] = 0.0;
   out_2030103927602867870[163] = 0.0;
   out_2030103927602867870[164] = 0.0;
   out_2030103927602867870[165] = 0.0;
   out_2030103927602867870[166] = 0.0;
   out_2030103927602867870[167] = 0.0;
   out_2030103927602867870[168] = 0.0;
   out_2030103927602867870[169] = 0.0;
   out_2030103927602867870[170] = 0.0;
   out_2030103927602867870[171] = 1.0;
   out_2030103927602867870[172] = 0.0;
   out_2030103927602867870[173] = 0.0;
   out_2030103927602867870[174] = 0.0;
   out_2030103927602867870[175] = 0.0;
   out_2030103927602867870[176] = 0.0;
   out_2030103927602867870[177] = 0.0;
   out_2030103927602867870[178] = 0.0;
   out_2030103927602867870[179] = 0.0;
   out_2030103927602867870[180] = 0.0;
   out_2030103927602867870[181] = 0.0;
   out_2030103927602867870[182] = 0.0;
   out_2030103927602867870[183] = 0.0;
   out_2030103927602867870[184] = 0.0;
   out_2030103927602867870[185] = 0.0;
   out_2030103927602867870[186] = 0.0;
   out_2030103927602867870[187] = 0.0;
   out_2030103927602867870[188] = 0.0;
   out_2030103927602867870[189] = 0.0;
   out_2030103927602867870[190] = 1.0;
   out_2030103927602867870[191] = 0.0;
   out_2030103927602867870[192] = 0.0;
   out_2030103927602867870[193] = 0.0;
   out_2030103927602867870[194] = 0.0;
   out_2030103927602867870[195] = 0.0;
   out_2030103927602867870[196] = 0.0;
   out_2030103927602867870[197] = 0.0;
   out_2030103927602867870[198] = 0.0;
   out_2030103927602867870[199] = 0.0;
   out_2030103927602867870[200] = 0.0;
   out_2030103927602867870[201] = 0.0;
   out_2030103927602867870[202] = 0.0;
   out_2030103927602867870[203] = 0.0;
   out_2030103927602867870[204] = 0.0;
   out_2030103927602867870[205] = 0.0;
   out_2030103927602867870[206] = 0.0;
   out_2030103927602867870[207] = 0.0;
   out_2030103927602867870[208] = 0.0;
   out_2030103927602867870[209] = 1.0;
   out_2030103927602867870[210] = 0.0;
   out_2030103927602867870[211] = 0.0;
   out_2030103927602867870[212] = 0.0;
   out_2030103927602867870[213] = 0.0;
   out_2030103927602867870[214] = 0.0;
   out_2030103927602867870[215] = 0.0;
   out_2030103927602867870[216] = 0.0;
   out_2030103927602867870[217] = 0.0;
   out_2030103927602867870[218] = 0.0;
   out_2030103927602867870[219] = 0.0;
   out_2030103927602867870[220] = 0.0;
   out_2030103927602867870[221] = 0.0;
   out_2030103927602867870[222] = 0.0;
   out_2030103927602867870[223] = 0.0;
   out_2030103927602867870[224] = 0.0;
   out_2030103927602867870[225] = 0.0;
   out_2030103927602867870[226] = 0.0;
   out_2030103927602867870[227] = 0.0;
   out_2030103927602867870[228] = 1.0;
   out_2030103927602867870[229] = 0.0;
   out_2030103927602867870[230] = 0.0;
   out_2030103927602867870[231] = 0.0;
   out_2030103927602867870[232] = 0.0;
   out_2030103927602867870[233] = 0.0;
   out_2030103927602867870[234] = 0.0;
   out_2030103927602867870[235] = 0.0;
   out_2030103927602867870[236] = 0.0;
   out_2030103927602867870[237] = 0.0;
   out_2030103927602867870[238] = 0.0;
   out_2030103927602867870[239] = 0.0;
   out_2030103927602867870[240] = 0.0;
   out_2030103927602867870[241] = 0.0;
   out_2030103927602867870[242] = 0.0;
   out_2030103927602867870[243] = 0.0;
   out_2030103927602867870[244] = 0.0;
   out_2030103927602867870[245] = 0.0;
   out_2030103927602867870[246] = 0.0;
   out_2030103927602867870[247] = 1.0;
   out_2030103927602867870[248] = 0.0;
   out_2030103927602867870[249] = 0.0;
   out_2030103927602867870[250] = 0.0;
   out_2030103927602867870[251] = 0.0;
   out_2030103927602867870[252] = 0.0;
   out_2030103927602867870[253] = 0.0;
   out_2030103927602867870[254] = 0.0;
   out_2030103927602867870[255] = 0.0;
   out_2030103927602867870[256] = 0.0;
   out_2030103927602867870[257] = 0.0;
   out_2030103927602867870[258] = 0.0;
   out_2030103927602867870[259] = 0.0;
   out_2030103927602867870[260] = 0.0;
   out_2030103927602867870[261] = 0.0;
   out_2030103927602867870[262] = 0.0;
   out_2030103927602867870[263] = 0.0;
   out_2030103927602867870[264] = 0.0;
   out_2030103927602867870[265] = 0.0;
   out_2030103927602867870[266] = 1.0;
   out_2030103927602867870[267] = 0.0;
   out_2030103927602867870[268] = 0.0;
   out_2030103927602867870[269] = 0.0;
   out_2030103927602867870[270] = 0.0;
   out_2030103927602867870[271] = 0.0;
   out_2030103927602867870[272] = 0.0;
   out_2030103927602867870[273] = 0.0;
   out_2030103927602867870[274] = 0.0;
   out_2030103927602867870[275] = 0.0;
   out_2030103927602867870[276] = 0.0;
   out_2030103927602867870[277] = 0.0;
   out_2030103927602867870[278] = 0.0;
   out_2030103927602867870[279] = 0.0;
   out_2030103927602867870[280] = 0.0;
   out_2030103927602867870[281] = 0.0;
   out_2030103927602867870[282] = 0.0;
   out_2030103927602867870[283] = 0.0;
   out_2030103927602867870[284] = 0.0;
   out_2030103927602867870[285] = 1.0;
   out_2030103927602867870[286] = 0.0;
   out_2030103927602867870[287] = 0.0;
   out_2030103927602867870[288] = 0.0;
   out_2030103927602867870[289] = 0.0;
   out_2030103927602867870[290] = 0.0;
   out_2030103927602867870[291] = 0.0;
   out_2030103927602867870[292] = 0.0;
   out_2030103927602867870[293] = 0.0;
   out_2030103927602867870[294] = 0.0;
   out_2030103927602867870[295] = 0.0;
   out_2030103927602867870[296] = 0.0;
   out_2030103927602867870[297] = 0.0;
   out_2030103927602867870[298] = 0.0;
   out_2030103927602867870[299] = 0.0;
   out_2030103927602867870[300] = 0.0;
   out_2030103927602867870[301] = 0.0;
   out_2030103927602867870[302] = 0.0;
   out_2030103927602867870[303] = 0.0;
   out_2030103927602867870[304] = 1.0;
   out_2030103927602867870[305] = 0.0;
   out_2030103927602867870[306] = 0.0;
   out_2030103927602867870[307] = 0.0;
   out_2030103927602867870[308] = 0.0;
   out_2030103927602867870[309] = 0.0;
   out_2030103927602867870[310] = 0.0;
   out_2030103927602867870[311] = 0.0;
   out_2030103927602867870[312] = 0.0;
   out_2030103927602867870[313] = 0.0;
   out_2030103927602867870[314] = 0.0;
   out_2030103927602867870[315] = 0.0;
   out_2030103927602867870[316] = 0.0;
   out_2030103927602867870[317] = 0.0;
   out_2030103927602867870[318] = 0.0;
   out_2030103927602867870[319] = 0.0;
   out_2030103927602867870[320] = 0.0;
   out_2030103927602867870[321] = 0.0;
   out_2030103927602867870[322] = 0.0;
   out_2030103927602867870[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6115286640722468499) {
   out_6115286640722468499[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6115286640722468499[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6115286640722468499[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6115286640722468499[3] = dt*state[12] + state[3];
   out_6115286640722468499[4] = dt*state[13] + state[4];
   out_6115286640722468499[5] = dt*state[14] + state[5];
   out_6115286640722468499[6] = state[6];
   out_6115286640722468499[7] = state[7];
   out_6115286640722468499[8] = state[8];
   out_6115286640722468499[9] = state[9];
   out_6115286640722468499[10] = state[10];
   out_6115286640722468499[11] = state[11];
   out_6115286640722468499[12] = state[12];
   out_6115286640722468499[13] = state[13];
   out_6115286640722468499[14] = state[14];
   out_6115286640722468499[15] = state[15];
   out_6115286640722468499[16] = state[16];
   out_6115286640722468499[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1397735330290296704) {
   out_1397735330290296704[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1397735330290296704[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1397735330290296704[2] = 0;
   out_1397735330290296704[3] = 0;
   out_1397735330290296704[4] = 0;
   out_1397735330290296704[5] = 0;
   out_1397735330290296704[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1397735330290296704[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1397735330290296704[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1397735330290296704[9] = 0;
   out_1397735330290296704[10] = 0;
   out_1397735330290296704[11] = 0;
   out_1397735330290296704[12] = 0;
   out_1397735330290296704[13] = 0;
   out_1397735330290296704[14] = 0;
   out_1397735330290296704[15] = 0;
   out_1397735330290296704[16] = 0;
   out_1397735330290296704[17] = 0;
   out_1397735330290296704[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1397735330290296704[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1397735330290296704[20] = 0;
   out_1397735330290296704[21] = 0;
   out_1397735330290296704[22] = 0;
   out_1397735330290296704[23] = 0;
   out_1397735330290296704[24] = 0;
   out_1397735330290296704[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1397735330290296704[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1397735330290296704[27] = 0;
   out_1397735330290296704[28] = 0;
   out_1397735330290296704[29] = 0;
   out_1397735330290296704[30] = 0;
   out_1397735330290296704[31] = 0;
   out_1397735330290296704[32] = 0;
   out_1397735330290296704[33] = 0;
   out_1397735330290296704[34] = 0;
   out_1397735330290296704[35] = 0;
   out_1397735330290296704[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1397735330290296704[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1397735330290296704[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1397735330290296704[39] = 0;
   out_1397735330290296704[40] = 0;
   out_1397735330290296704[41] = 0;
   out_1397735330290296704[42] = 0;
   out_1397735330290296704[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1397735330290296704[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1397735330290296704[45] = 0;
   out_1397735330290296704[46] = 0;
   out_1397735330290296704[47] = 0;
   out_1397735330290296704[48] = 0;
   out_1397735330290296704[49] = 0;
   out_1397735330290296704[50] = 0;
   out_1397735330290296704[51] = 0;
   out_1397735330290296704[52] = 0;
   out_1397735330290296704[53] = 0;
   out_1397735330290296704[54] = 0;
   out_1397735330290296704[55] = 0;
   out_1397735330290296704[56] = 0;
   out_1397735330290296704[57] = 1;
   out_1397735330290296704[58] = 0;
   out_1397735330290296704[59] = 0;
   out_1397735330290296704[60] = 0;
   out_1397735330290296704[61] = 0;
   out_1397735330290296704[62] = 0;
   out_1397735330290296704[63] = 0;
   out_1397735330290296704[64] = 0;
   out_1397735330290296704[65] = 0;
   out_1397735330290296704[66] = dt;
   out_1397735330290296704[67] = 0;
   out_1397735330290296704[68] = 0;
   out_1397735330290296704[69] = 0;
   out_1397735330290296704[70] = 0;
   out_1397735330290296704[71] = 0;
   out_1397735330290296704[72] = 0;
   out_1397735330290296704[73] = 0;
   out_1397735330290296704[74] = 0;
   out_1397735330290296704[75] = 0;
   out_1397735330290296704[76] = 1;
   out_1397735330290296704[77] = 0;
   out_1397735330290296704[78] = 0;
   out_1397735330290296704[79] = 0;
   out_1397735330290296704[80] = 0;
   out_1397735330290296704[81] = 0;
   out_1397735330290296704[82] = 0;
   out_1397735330290296704[83] = 0;
   out_1397735330290296704[84] = 0;
   out_1397735330290296704[85] = dt;
   out_1397735330290296704[86] = 0;
   out_1397735330290296704[87] = 0;
   out_1397735330290296704[88] = 0;
   out_1397735330290296704[89] = 0;
   out_1397735330290296704[90] = 0;
   out_1397735330290296704[91] = 0;
   out_1397735330290296704[92] = 0;
   out_1397735330290296704[93] = 0;
   out_1397735330290296704[94] = 0;
   out_1397735330290296704[95] = 1;
   out_1397735330290296704[96] = 0;
   out_1397735330290296704[97] = 0;
   out_1397735330290296704[98] = 0;
   out_1397735330290296704[99] = 0;
   out_1397735330290296704[100] = 0;
   out_1397735330290296704[101] = 0;
   out_1397735330290296704[102] = 0;
   out_1397735330290296704[103] = 0;
   out_1397735330290296704[104] = dt;
   out_1397735330290296704[105] = 0;
   out_1397735330290296704[106] = 0;
   out_1397735330290296704[107] = 0;
   out_1397735330290296704[108] = 0;
   out_1397735330290296704[109] = 0;
   out_1397735330290296704[110] = 0;
   out_1397735330290296704[111] = 0;
   out_1397735330290296704[112] = 0;
   out_1397735330290296704[113] = 0;
   out_1397735330290296704[114] = 1;
   out_1397735330290296704[115] = 0;
   out_1397735330290296704[116] = 0;
   out_1397735330290296704[117] = 0;
   out_1397735330290296704[118] = 0;
   out_1397735330290296704[119] = 0;
   out_1397735330290296704[120] = 0;
   out_1397735330290296704[121] = 0;
   out_1397735330290296704[122] = 0;
   out_1397735330290296704[123] = 0;
   out_1397735330290296704[124] = 0;
   out_1397735330290296704[125] = 0;
   out_1397735330290296704[126] = 0;
   out_1397735330290296704[127] = 0;
   out_1397735330290296704[128] = 0;
   out_1397735330290296704[129] = 0;
   out_1397735330290296704[130] = 0;
   out_1397735330290296704[131] = 0;
   out_1397735330290296704[132] = 0;
   out_1397735330290296704[133] = 1;
   out_1397735330290296704[134] = 0;
   out_1397735330290296704[135] = 0;
   out_1397735330290296704[136] = 0;
   out_1397735330290296704[137] = 0;
   out_1397735330290296704[138] = 0;
   out_1397735330290296704[139] = 0;
   out_1397735330290296704[140] = 0;
   out_1397735330290296704[141] = 0;
   out_1397735330290296704[142] = 0;
   out_1397735330290296704[143] = 0;
   out_1397735330290296704[144] = 0;
   out_1397735330290296704[145] = 0;
   out_1397735330290296704[146] = 0;
   out_1397735330290296704[147] = 0;
   out_1397735330290296704[148] = 0;
   out_1397735330290296704[149] = 0;
   out_1397735330290296704[150] = 0;
   out_1397735330290296704[151] = 0;
   out_1397735330290296704[152] = 1;
   out_1397735330290296704[153] = 0;
   out_1397735330290296704[154] = 0;
   out_1397735330290296704[155] = 0;
   out_1397735330290296704[156] = 0;
   out_1397735330290296704[157] = 0;
   out_1397735330290296704[158] = 0;
   out_1397735330290296704[159] = 0;
   out_1397735330290296704[160] = 0;
   out_1397735330290296704[161] = 0;
   out_1397735330290296704[162] = 0;
   out_1397735330290296704[163] = 0;
   out_1397735330290296704[164] = 0;
   out_1397735330290296704[165] = 0;
   out_1397735330290296704[166] = 0;
   out_1397735330290296704[167] = 0;
   out_1397735330290296704[168] = 0;
   out_1397735330290296704[169] = 0;
   out_1397735330290296704[170] = 0;
   out_1397735330290296704[171] = 1;
   out_1397735330290296704[172] = 0;
   out_1397735330290296704[173] = 0;
   out_1397735330290296704[174] = 0;
   out_1397735330290296704[175] = 0;
   out_1397735330290296704[176] = 0;
   out_1397735330290296704[177] = 0;
   out_1397735330290296704[178] = 0;
   out_1397735330290296704[179] = 0;
   out_1397735330290296704[180] = 0;
   out_1397735330290296704[181] = 0;
   out_1397735330290296704[182] = 0;
   out_1397735330290296704[183] = 0;
   out_1397735330290296704[184] = 0;
   out_1397735330290296704[185] = 0;
   out_1397735330290296704[186] = 0;
   out_1397735330290296704[187] = 0;
   out_1397735330290296704[188] = 0;
   out_1397735330290296704[189] = 0;
   out_1397735330290296704[190] = 1;
   out_1397735330290296704[191] = 0;
   out_1397735330290296704[192] = 0;
   out_1397735330290296704[193] = 0;
   out_1397735330290296704[194] = 0;
   out_1397735330290296704[195] = 0;
   out_1397735330290296704[196] = 0;
   out_1397735330290296704[197] = 0;
   out_1397735330290296704[198] = 0;
   out_1397735330290296704[199] = 0;
   out_1397735330290296704[200] = 0;
   out_1397735330290296704[201] = 0;
   out_1397735330290296704[202] = 0;
   out_1397735330290296704[203] = 0;
   out_1397735330290296704[204] = 0;
   out_1397735330290296704[205] = 0;
   out_1397735330290296704[206] = 0;
   out_1397735330290296704[207] = 0;
   out_1397735330290296704[208] = 0;
   out_1397735330290296704[209] = 1;
   out_1397735330290296704[210] = 0;
   out_1397735330290296704[211] = 0;
   out_1397735330290296704[212] = 0;
   out_1397735330290296704[213] = 0;
   out_1397735330290296704[214] = 0;
   out_1397735330290296704[215] = 0;
   out_1397735330290296704[216] = 0;
   out_1397735330290296704[217] = 0;
   out_1397735330290296704[218] = 0;
   out_1397735330290296704[219] = 0;
   out_1397735330290296704[220] = 0;
   out_1397735330290296704[221] = 0;
   out_1397735330290296704[222] = 0;
   out_1397735330290296704[223] = 0;
   out_1397735330290296704[224] = 0;
   out_1397735330290296704[225] = 0;
   out_1397735330290296704[226] = 0;
   out_1397735330290296704[227] = 0;
   out_1397735330290296704[228] = 1;
   out_1397735330290296704[229] = 0;
   out_1397735330290296704[230] = 0;
   out_1397735330290296704[231] = 0;
   out_1397735330290296704[232] = 0;
   out_1397735330290296704[233] = 0;
   out_1397735330290296704[234] = 0;
   out_1397735330290296704[235] = 0;
   out_1397735330290296704[236] = 0;
   out_1397735330290296704[237] = 0;
   out_1397735330290296704[238] = 0;
   out_1397735330290296704[239] = 0;
   out_1397735330290296704[240] = 0;
   out_1397735330290296704[241] = 0;
   out_1397735330290296704[242] = 0;
   out_1397735330290296704[243] = 0;
   out_1397735330290296704[244] = 0;
   out_1397735330290296704[245] = 0;
   out_1397735330290296704[246] = 0;
   out_1397735330290296704[247] = 1;
   out_1397735330290296704[248] = 0;
   out_1397735330290296704[249] = 0;
   out_1397735330290296704[250] = 0;
   out_1397735330290296704[251] = 0;
   out_1397735330290296704[252] = 0;
   out_1397735330290296704[253] = 0;
   out_1397735330290296704[254] = 0;
   out_1397735330290296704[255] = 0;
   out_1397735330290296704[256] = 0;
   out_1397735330290296704[257] = 0;
   out_1397735330290296704[258] = 0;
   out_1397735330290296704[259] = 0;
   out_1397735330290296704[260] = 0;
   out_1397735330290296704[261] = 0;
   out_1397735330290296704[262] = 0;
   out_1397735330290296704[263] = 0;
   out_1397735330290296704[264] = 0;
   out_1397735330290296704[265] = 0;
   out_1397735330290296704[266] = 1;
   out_1397735330290296704[267] = 0;
   out_1397735330290296704[268] = 0;
   out_1397735330290296704[269] = 0;
   out_1397735330290296704[270] = 0;
   out_1397735330290296704[271] = 0;
   out_1397735330290296704[272] = 0;
   out_1397735330290296704[273] = 0;
   out_1397735330290296704[274] = 0;
   out_1397735330290296704[275] = 0;
   out_1397735330290296704[276] = 0;
   out_1397735330290296704[277] = 0;
   out_1397735330290296704[278] = 0;
   out_1397735330290296704[279] = 0;
   out_1397735330290296704[280] = 0;
   out_1397735330290296704[281] = 0;
   out_1397735330290296704[282] = 0;
   out_1397735330290296704[283] = 0;
   out_1397735330290296704[284] = 0;
   out_1397735330290296704[285] = 1;
   out_1397735330290296704[286] = 0;
   out_1397735330290296704[287] = 0;
   out_1397735330290296704[288] = 0;
   out_1397735330290296704[289] = 0;
   out_1397735330290296704[290] = 0;
   out_1397735330290296704[291] = 0;
   out_1397735330290296704[292] = 0;
   out_1397735330290296704[293] = 0;
   out_1397735330290296704[294] = 0;
   out_1397735330290296704[295] = 0;
   out_1397735330290296704[296] = 0;
   out_1397735330290296704[297] = 0;
   out_1397735330290296704[298] = 0;
   out_1397735330290296704[299] = 0;
   out_1397735330290296704[300] = 0;
   out_1397735330290296704[301] = 0;
   out_1397735330290296704[302] = 0;
   out_1397735330290296704[303] = 0;
   out_1397735330290296704[304] = 1;
   out_1397735330290296704[305] = 0;
   out_1397735330290296704[306] = 0;
   out_1397735330290296704[307] = 0;
   out_1397735330290296704[308] = 0;
   out_1397735330290296704[309] = 0;
   out_1397735330290296704[310] = 0;
   out_1397735330290296704[311] = 0;
   out_1397735330290296704[312] = 0;
   out_1397735330290296704[313] = 0;
   out_1397735330290296704[314] = 0;
   out_1397735330290296704[315] = 0;
   out_1397735330290296704[316] = 0;
   out_1397735330290296704[317] = 0;
   out_1397735330290296704[318] = 0;
   out_1397735330290296704[319] = 0;
   out_1397735330290296704[320] = 0;
   out_1397735330290296704[321] = 0;
   out_1397735330290296704[322] = 0;
   out_1397735330290296704[323] = 1;
}
void h_4(double *state, double *unused, double *out_8260322168641743613) {
   out_8260322168641743613[0] = state[6] + state[9];
   out_8260322168641743613[1] = state[7] + state[10];
   out_8260322168641743613[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3122414457436212865) {
   out_3122414457436212865[0] = 0;
   out_3122414457436212865[1] = 0;
   out_3122414457436212865[2] = 0;
   out_3122414457436212865[3] = 0;
   out_3122414457436212865[4] = 0;
   out_3122414457436212865[5] = 0;
   out_3122414457436212865[6] = 1;
   out_3122414457436212865[7] = 0;
   out_3122414457436212865[8] = 0;
   out_3122414457436212865[9] = 1;
   out_3122414457436212865[10] = 0;
   out_3122414457436212865[11] = 0;
   out_3122414457436212865[12] = 0;
   out_3122414457436212865[13] = 0;
   out_3122414457436212865[14] = 0;
   out_3122414457436212865[15] = 0;
   out_3122414457436212865[16] = 0;
   out_3122414457436212865[17] = 0;
   out_3122414457436212865[18] = 0;
   out_3122414457436212865[19] = 0;
   out_3122414457436212865[20] = 0;
   out_3122414457436212865[21] = 0;
   out_3122414457436212865[22] = 0;
   out_3122414457436212865[23] = 0;
   out_3122414457436212865[24] = 0;
   out_3122414457436212865[25] = 1;
   out_3122414457436212865[26] = 0;
   out_3122414457436212865[27] = 0;
   out_3122414457436212865[28] = 1;
   out_3122414457436212865[29] = 0;
   out_3122414457436212865[30] = 0;
   out_3122414457436212865[31] = 0;
   out_3122414457436212865[32] = 0;
   out_3122414457436212865[33] = 0;
   out_3122414457436212865[34] = 0;
   out_3122414457436212865[35] = 0;
   out_3122414457436212865[36] = 0;
   out_3122414457436212865[37] = 0;
   out_3122414457436212865[38] = 0;
   out_3122414457436212865[39] = 0;
   out_3122414457436212865[40] = 0;
   out_3122414457436212865[41] = 0;
   out_3122414457436212865[42] = 0;
   out_3122414457436212865[43] = 0;
   out_3122414457436212865[44] = 1;
   out_3122414457436212865[45] = 0;
   out_3122414457436212865[46] = 0;
   out_3122414457436212865[47] = 1;
   out_3122414457436212865[48] = 0;
   out_3122414457436212865[49] = 0;
   out_3122414457436212865[50] = 0;
   out_3122414457436212865[51] = 0;
   out_3122414457436212865[52] = 0;
   out_3122414457436212865[53] = 0;
}
void h_10(double *state, double *unused, double *out_4665443485724207746) {
   out_4665443485724207746[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4665443485724207746[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4665443485724207746[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6817868010481187953) {
   out_6817868010481187953[0] = 0;
   out_6817868010481187953[1] = 9.8100000000000005*cos(state[1]);
   out_6817868010481187953[2] = 0;
   out_6817868010481187953[3] = 0;
   out_6817868010481187953[4] = -state[8];
   out_6817868010481187953[5] = state[7];
   out_6817868010481187953[6] = 0;
   out_6817868010481187953[7] = state[5];
   out_6817868010481187953[8] = -state[4];
   out_6817868010481187953[9] = 0;
   out_6817868010481187953[10] = 0;
   out_6817868010481187953[11] = 0;
   out_6817868010481187953[12] = 1;
   out_6817868010481187953[13] = 0;
   out_6817868010481187953[14] = 0;
   out_6817868010481187953[15] = 1;
   out_6817868010481187953[16] = 0;
   out_6817868010481187953[17] = 0;
   out_6817868010481187953[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6817868010481187953[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6817868010481187953[20] = 0;
   out_6817868010481187953[21] = state[8];
   out_6817868010481187953[22] = 0;
   out_6817868010481187953[23] = -state[6];
   out_6817868010481187953[24] = -state[5];
   out_6817868010481187953[25] = 0;
   out_6817868010481187953[26] = state[3];
   out_6817868010481187953[27] = 0;
   out_6817868010481187953[28] = 0;
   out_6817868010481187953[29] = 0;
   out_6817868010481187953[30] = 0;
   out_6817868010481187953[31] = 1;
   out_6817868010481187953[32] = 0;
   out_6817868010481187953[33] = 0;
   out_6817868010481187953[34] = 1;
   out_6817868010481187953[35] = 0;
   out_6817868010481187953[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6817868010481187953[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6817868010481187953[38] = 0;
   out_6817868010481187953[39] = -state[7];
   out_6817868010481187953[40] = state[6];
   out_6817868010481187953[41] = 0;
   out_6817868010481187953[42] = state[4];
   out_6817868010481187953[43] = -state[3];
   out_6817868010481187953[44] = 0;
   out_6817868010481187953[45] = 0;
   out_6817868010481187953[46] = 0;
   out_6817868010481187953[47] = 0;
   out_6817868010481187953[48] = 0;
   out_6817868010481187953[49] = 0;
   out_6817868010481187953[50] = 1;
   out_6817868010481187953[51] = 0;
   out_6817868010481187953[52] = 0;
   out_6817868010481187953[53] = 1;
}
void h_13(double *state, double *unused, double *out_7748198158199272986) {
   out_7748198158199272986[0] = state[3];
   out_7748198158199272986[1] = state[4];
   out_7748198158199272986[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6334688282768545666) {
   out_6334688282768545666[0] = 0;
   out_6334688282768545666[1] = 0;
   out_6334688282768545666[2] = 0;
   out_6334688282768545666[3] = 1;
   out_6334688282768545666[4] = 0;
   out_6334688282768545666[5] = 0;
   out_6334688282768545666[6] = 0;
   out_6334688282768545666[7] = 0;
   out_6334688282768545666[8] = 0;
   out_6334688282768545666[9] = 0;
   out_6334688282768545666[10] = 0;
   out_6334688282768545666[11] = 0;
   out_6334688282768545666[12] = 0;
   out_6334688282768545666[13] = 0;
   out_6334688282768545666[14] = 0;
   out_6334688282768545666[15] = 0;
   out_6334688282768545666[16] = 0;
   out_6334688282768545666[17] = 0;
   out_6334688282768545666[18] = 0;
   out_6334688282768545666[19] = 0;
   out_6334688282768545666[20] = 0;
   out_6334688282768545666[21] = 0;
   out_6334688282768545666[22] = 1;
   out_6334688282768545666[23] = 0;
   out_6334688282768545666[24] = 0;
   out_6334688282768545666[25] = 0;
   out_6334688282768545666[26] = 0;
   out_6334688282768545666[27] = 0;
   out_6334688282768545666[28] = 0;
   out_6334688282768545666[29] = 0;
   out_6334688282768545666[30] = 0;
   out_6334688282768545666[31] = 0;
   out_6334688282768545666[32] = 0;
   out_6334688282768545666[33] = 0;
   out_6334688282768545666[34] = 0;
   out_6334688282768545666[35] = 0;
   out_6334688282768545666[36] = 0;
   out_6334688282768545666[37] = 0;
   out_6334688282768545666[38] = 0;
   out_6334688282768545666[39] = 0;
   out_6334688282768545666[40] = 0;
   out_6334688282768545666[41] = 1;
   out_6334688282768545666[42] = 0;
   out_6334688282768545666[43] = 0;
   out_6334688282768545666[44] = 0;
   out_6334688282768545666[45] = 0;
   out_6334688282768545666[46] = 0;
   out_6334688282768545666[47] = 0;
   out_6334688282768545666[48] = 0;
   out_6334688282768545666[49] = 0;
   out_6334688282768545666[50] = 0;
   out_6334688282768545666[51] = 0;
   out_6334688282768545666[52] = 0;
   out_6334688282768545666[53] = 0;
}
void h_14(double *state, double *unused, double *out_4800014544602959970) {
   out_4800014544602959970[0] = state[6];
   out_4800014544602959970[1] = state[7];
   out_4800014544602959970[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7085655313775697394) {
   out_7085655313775697394[0] = 0;
   out_7085655313775697394[1] = 0;
   out_7085655313775697394[2] = 0;
   out_7085655313775697394[3] = 0;
   out_7085655313775697394[4] = 0;
   out_7085655313775697394[5] = 0;
   out_7085655313775697394[6] = 1;
   out_7085655313775697394[7] = 0;
   out_7085655313775697394[8] = 0;
   out_7085655313775697394[9] = 0;
   out_7085655313775697394[10] = 0;
   out_7085655313775697394[11] = 0;
   out_7085655313775697394[12] = 0;
   out_7085655313775697394[13] = 0;
   out_7085655313775697394[14] = 0;
   out_7085655313775697394[15] = 0;
   out_7085655313775697394[16] = 0;
   out_7085655313775697394[17] = 0;
   out_7085655313775697394[18] = 0;
   out_7085655313775697394[19] = 0;
   out_7085655313775697394[20] = 0;
   out_7085655313775697394[21] = 0;
   out_7085655313775697394[22] = 0;
   out_7085655313775697394[23] = 0;
   out_7085655313775697394[24] = 0;
   out_7085655313775697394[25] = 1;
   out_7085655313775697394[26] = 0;
   out_7085655313775697394[27] = 0;
   out_7085655313775697394[28] = 0;
   out_7085655313775697394[29] = 0;
   out_7085655313775697394[30] = 0;
   out_7085655313775697394[31] = 0;
   out_7085655313775697394[32] = 0;
   out_7085655313775697394[33] = 0;
   out_7085655313775697394[34] = 0;
   out_7085655313775697394[35] = 0;
   out_7085655313775697394[36] = 0;
   out_7085655313775697394[37] = 0;
   out_7085655313775697394[38] = 0;
   out_7085655313775697394[39] = 0;
   out_7085655313775697394[40] = 0;
   out_7085655313775697394[41] = 0;
   out_7085655313775697394[42] = 0;
   out_7085655313775697394[43] = 0;
   out_7085655313775697394[44] = 1;
   out_7085655313775697394[45] = 0;
   out_7085655313775697394[46] = 0;
   out_7085655313775697394[47] = 0;
   out_7085655313775697394[48] = 0;
   out_7085655313775697394[49] = 0;
   out_7085655313775697394[50] = 0;
   out_7085655313775697394[51] = 0;
   out_7085655313775697394[52] = 0;
   out_7085655313775697394[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_922193101067285530) {
  err_fun(nom_x, delta_x, out_922193101067285530);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8425682793220300044) {
  inv_err_fun(nom_x, true_x, out_8425682793220300044);
}
void pose_H_mod_fun(double *state, double *out_2030103927602867870) {
  H_mod_fun(state, out_2030103927602867870);
}
void pose_f_fun(double *state, double dt, double *out_6115286640722468499) {
  f_fun(state,  dt, out_6115286640722468499);
}
void pose_F_fun(double *state, double dt, double *out_1397735330290296704) {
  F_fun(state,  dt, out_1397735330290296704);
}
void pose_h_4(double *state, double *unused, double *out_8260322168641743613) {
  h_4(state, unused, out_8260322168641743613);
}
void pose_H_4(double *state, double *unused, double *out_3122414457436212865) {
  H_4(state, unused, out_3122414457436212865);
}
void pose_h_10(double *state, double *unused, double *out_4665443485724207746) {
  h_10(state, unused, out_4665443485724207746);
}
void pose_H_10(double *state, double *unused, double *out_6817868010481187953) {
  H_10(state, unused, out_6817868010481187953);
}
void pose_h_13(double *state, double *unused, double *out_7748198158199272986) {
  h_13(state, unused, out_7748198158199272986);
}
void pose_H_13(double *state, double *unused, double *out_6334688282768545666) {
  H_13(state, unused, out_6334688282768545666);
}
void pose_h_14(double *state, double *unused, double *out_4800014544602959970) {
  h_14(state, unused, out_4800014544602959970);
}
void pose_H_14(double *state, double *unused, double *out_7085655313775697394) {
  H_14(state, unused, out_7085655313775697394);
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
