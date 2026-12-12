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
void err_fun(double *nom_x, double *delta_x, double *out_4879993572104015613) {
   out_4879993572104015613[0] = delta_x[0] + nom_x[0];
   out_4879993572104015613[1] = delta_x[1] + nom_x[1];
   out_4879993572104015613[2] = delta_x[2] + nom_x[2];
   out_4879993572104015613[3] = delta_x[3] + nom_x[3];
   out_4879993572104015613[4] = delta_x[4] + nom_x[4];
   out_4879993572104015613[5] = delta_x[5] + nom_x[5];
   out_4879993572104015613[6] = delta_x[6] + nom_x[6];
   out_4879993572104015613[7] = delta_x[7] + nom_x[7];
   out_4879993572104015613[8] = delta_x[8] + nom_x[8];
   out_4879993572104015613[9] = delta_x[9] + nom_x[9];
   out_4879993572104015613[10] = delta_x[10] + nom_x[10];
   out_4879993572104015613[11] = delta_x[11] + nom_x[11];
   out_4879993572104015613[12] = delta_x[12] + nom_x[12];
   out_4879993572104015613[13] = delta_x[13] + nom_x[13];
   out_4879993572104015613[14] = delta_x[14] + nom_x[14];
   out_4879993572104015613[15] = delta_x[15] + nom_x[15];
   out_4879993572104015613[16] = delta_x[16] + nom_x[16];
   out_4879993572104015613[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5769934291367571204) {
   out_5769934291367571204[0] = -nom_x[0] + true_x[0];
   out_5769934291367571204[1] = -nom_x[1] + true_x[1];
   out_5769934291367571204[2] = -nom_x[2] + true_x[2];
   out_5769934291367571204[3] = -nom_x[3] + true_x[3];
   out_5769934291367571204[4] = -nom_x[4] + true_x[4];
   out_5769934291367571204[5] = -nom_x[5] + true_x[5];
   out_5769934291367571204[6] = -nom_x[6] + true_x[6];
   out_5769934291367571204[7] = -nom_x[7] + true_x[7];
   out_5769934291367571204[8] = -nom_x[8] + true_x[8];
   out_5769934291367571204[9] = -nom_x[9] + true_x[9];
   out_5769934291367571204[10] = -nom_x[10] + true_x[10];
   out_5769934291367571204[11] = -nom_x[11] + true_x[11];
   out_5769934291367571204[12] = -nom_x[12] + true_x[12];
   out_5769934291367571204[13] = -nom_x[13] + true_x[13];
   out_5769934291367571204[14] = -nom_x[14] + true_x[14];
   out_5769934291367571204[15] = -nom_x[15] + true_x[15];
   out_5769934291367571204[16] = -nom_x[16] + true_x[16];
   out_5769934291367571204[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_970324675541707578) {
   out_970324675541707578[0] = 1.0;
   out_970324675541707578[1] = 0.0;
   out_970324675541707578[2] = 0.0;
   out_970324675541707578[3] = 0.0;
   out_970324675541707578[4] = 0.0;
   out_970324675541707578[5] = 0.0;
   out_970324675541707578[6] = 0.0;
   out_970324675541707578[7] = 0.0;
   out_970324675541707578[8] = 0.0;
   out_970324675541707578[9] = 0.0;
   out_970324675541707578[10] = 0.0;
   out_970324675541707578[11] = 0.0;
   out_970324675541707578[12] = 0.0;
   out_970324675541707578[13] = 0.0;
   out_970324675541707578[14] = 0.0;
   out_970324675541707578[15] = 0.0;
   out_970324675541707578[16] = 0.0;
   out_970324675541707578[17] = 0.0;
   out_970324675541707578[18] = 0.0;
   out_970324675541707578[19] = 1.0;
   out_970324675541707578[20] = 0.0;
   out_970324675541707578[21] = 0.0;
   out_970324675541707578[22] = 0.0;
   out_970324675541707578[23] = 0.0;
   out_970324675541707578[24] = 0.0;
   out_970324675541707578[25] = 0.0;
   out_970324675541707578[26] = 0.0;
   out_970324675541707578[27] = 0.0;
   out_970324675541707578[28] = 0.0;
   out_970324675541707578[29] = 0.0;
   out_970324675541707578[30] = 0.0;
   out_970324675541707578[31] = 0.0;
   out_970324675541707578[32] = 0.0;
   out_970324675541707578[33] = 0.0;
   out_970324675541707578[34] = 0.0;
   out_970324675541707578[35] = 0.0;
   out_970324675541707578[36] = 0.0;
   out_970324675541707578[37] = 0.0;
   out_970324675541707578[38] = 1.0;
   out_970324675541707578[39] = 0.0;
   out_970324675541707578[40] = 0.0;
   out_970324675541707578[41] = 0.0;
   out_970324675541707578[42] = 0.0;
   out_970324675541707578[43] = 0.0;
   out_970324675541707578[44] = 0.0;
   out_970324675541707578[45] = 0.0;
   out_970324675541707578[46] = 0.0;
   out_970324675541707578[47] = 0.0;
   out_970324675541707578[48] = 0.0;
   out_970324675541707578[49] = 0.0;
   out_970324675541707578[50] = 0.0;
   out_970324675541707578[51] = 0.0;
   out_970324675541707578[52] = 0.0;
   out_970324675541707578[53] = 0.0;
   out_970324675541707578[54] = 0.0;
   out_970324675541707578[55] = 0.0;
   out_970324675541707578[56] = 0.0;
   out_970324675541707578[57] = 1.0;
   out_970324675541707578[58] = 0.0;
   out_970324675541707578[59] = 0.0;
   out_970324675541707578[60] = 0.0;
   out_970324675541707578[61] = 0.0;
   out_970324675541707578[62] = 0.0;
   out_970324675541707578[63] = 0.0;
   out_970324675541707578[64] = 0.0;
   out_970324675541707578[65] = 0.0;
   out_970324675541707578[66] = 0.0;
   out_970324675541707578[67] = 0.0;
   out_970324675541707578[68] = 0.0;
   out_970324675541707578[69] = 0.0;
   out_970324675541707578[70] = 0.0;
   out_970324675541707578[71] = 0.0;
   out_970324675541707578[72] = 0.0;
   out_970324675541707578[73] = 0.0;
   out_970324675541707578[74] = 0.0;
   out_970324675541707578[75] = 0.0;
   out_970324675541707578[76] = 1.0;
   out_970324675541707578[77] = 0.0;
   out_970324675541707578[78] = 0.0;
   out_970324675541707578[79] = 0.0;
   out_970324675541707578[80] = 0.0;
   out_970324675541707578[81] = 0.0;
   out_970324675541707578[82] = 0.0;
   out_970324675541707578[83] = 0.0;
   out_970324675541707578[84] = 0.0;
   out_970324675541707578[85] = 0.0;
   out_970324675541707578[86] = 0.0;
   out_970324675541707578[87] = 0.0;
   out_970324675541707578[88] = 0.0;
   out_970324675541707578[89] = 0.0;
   out_970324675541707578[90] = 0.0;
   out_970324675541707578[91] = 0.0;
   out_970324675541707578[92] = 0.0;
   out_970324675541707578[93] = 0.0;
   out_970324675541707578[94] = 0.0;
   out_970324675541707578[95] = 1.0;
   out_970324675541707578[96] = 0.0;
   out_970324675541707578[97] = 0.0;
   out_970324675541707578[98] = 0.0;
   out_970324675541707578[99] = 0.0;
   out_970324675541707578[100] = 0.0;
   out_970324675541707578[101] = 0.0;
   out_970324675541707578[102] = 0.0;
   out_970324675541707578[103] = 0.0;
   out_970324675541707578[104] = 0.0;
   out_970324675541707578[105] = 0.0;
   out_970324675541707578[106] = 0.0;
   out_970324675541707578[107] = 0.0;
   out_970324675541707578[108] = 0.0;
   out_970324675541707578[109] = 0.0;
   out_970324675541707578[110] = 0.0;
   out_970324675541707578[111] = 0.0;
   out_970324675541707578[112] = 0.0;
   out_970324675541707578[113] = 0.0;
   out_970324675541707578[114] = 1.0;
   out_970324675541707578[115] = 0.0;
   out_970324675541707578[116] = 0.0;
   out_970324675541707578[117] = 0.0;
   out_970324675541707578[118] = 0.0;
   out_970324675541707578[119] = 0.0;
   out_970324675541707578[120] = 0.0;
   out_970324675541707578[121] = 0.0;
   out_970324675541707578[122] = 0.0;
   out_970324675541707578[123] = 0.0;
   out_970324675541707578[124] = 0.0;
   out_970324675541707578[125] = 0.0;
   out_970324675541707578[126] = 0.0;
   out_970324675541707578[127] = 0.0;
   out_970324675541707578[128] = 0.0;
   out_970324675541707578[129] = 0.0;
   out_970324675541707578[130] = 0.0;
   out_970324675541707578[131] = 0.0;
   out_970324675541707578[132] = 0.0;
   out_970324675541707578[133] = 1.0;
   out_970324675541707578[134] = 0.0;
   out_970324675541707578[135] = 0.0;
   out_970324675541707578[136] = 0.0;
   out_970324675541707578[137] = 0.0;
   out_970324675541707578[138] = 0.0;
   out_970324675541707578[139] = 0.0;
   out_970324675541707578[140] = 0.0;
   out_970324675541707578[141] = 0.0;
   out_970324675541707578[142] = 0.0;
   out_970324675541707578[143] = 0.0;
   out_970324675541707578[144] = 0.0;
   out_970324675541707578[145] = 0.0;
   out_970324675541707578[146] = 0.0;
   out_970324675541707578[147] = 0.0;
   out_970324675541707578[148] = 0.0;
   out_970324675541707578[149] = 0.0;
   out_970324675541707578[150] = 0.0;
   out_970324675541707578[151] = 0.0;
   out_970324675541707578[152] = 1.0;
   out_970324675541707578[153] = 0.0;
   out_970324675541707578[154] = 0.0;
   out_970324675541707578[155] = 0.0;
   out_970324675541707578[156] = 0.0;
   out_970324675541707578[157] = 0.0;
   out_970324675541707578[158] = 0.0;
   out_970324675541707578[159] = 0.0;
   out_970324675541707578[160] = 0.0;
   out_970324675541707578[161] = 0.0;
   out_970324675541707578[162] = 0.0;
   out_970324675541707578[163] = 0.0;
   out_970324675541707578[164] = 0.0;
   out_970324675541707578[165] = 0.0;
   out_970324675541707578[166] = 0.0;
   out_970324675541707578[167] = 0.0;
   out_970324675541707578[168] = 0.0;
   out_970324675541707578[169] = 0.0;
   out_970324675541707578[170] = 0.0;
   out_970324675541707578[171] = 1.0;
   out_970324675541707578[172] = 0.0;
   out_970324675541707578[173] = 0.0;
   out_970324675541707578[174] = 0.0;
   out_970324675541707578[175] = 0.0;
   out_970324675541707578[176] = 0.0;
   out_970324675541707578[177] = 0.0;
   out_970324675541707578[178] = 0.0;
   out_970324675541707578[179] = 0.0;
   out_970324675541707578[180] = 0.0;
   out_970324675541707578[181] = 0.0;
   out_970324675541707578[182] = 0.0;
   out_970324675541707578[183] = 0.0;
   out_970324675541707578[184] = 0.0;
   out_970324675541707578[185] = 0.0;
   out_970324675541707578[186] = 0.0;
   out_970324675541707578[187] = 0.0;
   out_970324675541707578[188] = 0.0;
   out_970324675541707578[189] = 0.0;
   out_970324675541707578[190] = 1.0;
   out_970324675541707578[191] = 0.0;
   out_970324675541707578[192] = 0.0;
   out_970324675541707578[193] = 0.0;
   out_970324675541707578[194] = 0.0;
   out_970324675541707578[195] = 0.0;
   out_970324675541707578[196] = 0.0;
   out_970324675541707578[197] = 0.0;
   out_970324675541707578[198] = 0.0;
   out_970324675541707578[199] = 0.0;
   out_970324675541707578[200] = 0.0;
   out_970324675541707578[201] = 0.0;
   out_970324675541707578[202] = 0.0;
   out_970324675541707578[203] = 0.0;
   out_970324675541707578[204] = 0.0;
   out_970324675541707578[205] = 0.0;
   out_970324675541707578[206] = 0.0;
   out_970324675541707578[207] = 0.0;
   out_970324675541707578[208] = 0.0;
   out_970324675541707578[209] = 1.0;
   out_970324675541707578[210] = 0.0;
   out_970324675541707578[211] = 0.0;
   out_970324675541707578[212] = 0.0;
   out_970324675541707578[213] = 0.0;
   out_970324675541707578[214] = 0.0;
   out_970324675541707578[215] = 0.0;
   out_970324675541707578[216] = 0.0;
   out_970324675541707578[217] = 0.0;
   out_970324675541707578[218] = 0.0;
   out_970324675541707578[219] = 0.0;
   out_970324675541707578[220] = 0.0;
   out_970324675541707578[221] = 0.0;
   out_970324675541707578[222] = 0.0;
   out_970324675541707578[223] = 0.0;
   out_970324675541707578[224] = 0.0;
   out_970324675541707578[225] = 0.0;
   out_970324675541707578[226] = 0.0;
   out_970324675541707578[227] = 0.0;
   out_970324675541707578[228] = 1.0;
   out_970324675541707578[229] = 0.0;
   out_970324675541707578[230] = 0.0;
   out_970324675541707578[231] = 0.0;
   out_970324675541707578[232] = 0.0;
   out_970324675541707578[233] = 0.0;
   out_970324675541707578[234] = 0.0;
   out_970324675541707578[235] = 0.0;
   out_970324675541707578[236] = 0.0;
   out_970324675541707578[237] = 0.0;
   out_970324675541707578[238] = 0.0;
   out_970324675541707578[239] = 0.0;
   out_970324675541707578[240] = 0.0;
   out_970324675541707578[241] = 0.0;
   out_970324675541707578[242] = 0.0;
   out_970324675541707578[243] = 0.0;
   out_970324675541707578[244] = 0.0;
   out_970324675541707578[245] = 0.0;
   out_970324675541707578[246] = 0.0;
   out_970324675541707578[247] = 1.0;
   out_970324675541707578[248] = 0.0;
   out_970324675541707578[249] = 0.0;
   out_970324675541707578[250] = 0.0;
   out_970324675541707578[251] = 0.0;
   out_970324675541707578[252] = 0.0;
   out_970324675541707578[253] = 0.0;
   out_970324675541707578[254] = 0.0;
   out_970324675541707578[255] = 0.0;
   out_970324675541707578[256] = 0.0;
   out_970324675541707578[257] = 0.0;
   out_970324675541707578[258] = 0.0;
   out_970324675541707578[259] = 0.0;
   out_970324675541707578[260] = 0.0;
   out_970324675541707578[261] = 0.0;
   out_970324675541707578[262] = 0.0;
   out_970324675541707578[263] = 0.0;
   out_970324675541707578[264] = 0.0;
   out_970324675541707578[265] = 0.0;
   out_970324675541707578[266] = 1.0;
   out_970324675541707578[267] = 0.0;
   out_970324675541707578[268] = 0.0;
   out_970324675541707578[269] = 0.0;
   out_970324675541707578[270] = 0.0;
   out_970324675541707578[271] = 0.0;
   out_970324675541707578[272] = 0.0;
   out_970324675541707578[273] = 0.0;
   out_970324675541707578[274] = 0.0;
   out_970324675541707578[275] = 0.0;
   out_970324675541707578[276] = 0.0;
   out_970324675541707578[277] = 0.0;
   out_970324675541707578[278] = 0.0;
   out_970324675541707578[279] = 0.0;
   out_970324675541707578[280] = 0.0;
   out_970324675541707578[281] = 0.0;
   out_970324675541707578[282] = 0.0;
   out_970324675541707578[283] = 0.0;
   out_970324675541707578[284] = 0.0;
   out_970324675541707578[285] = 1.0;
   out_970324675541707578[286] = 0.0;
   out_970324675541707578[287] = 0.0;
   out_970324675541707578[288] = 0.0;
   out_970324675541707578[289] = 0.0;
   out_970324675541707578[290] = 0.0;
   out_970324675541707578[291] = 0.0;
   out_970324675541707578[292] = 0.0;
   out_970324675541707578[293] = 0.0;
   out_970324675541707578[294] = 0.0;
   out_970324675541707578[295] = 0.0;
   out_970324675541707578[296] = 0.0;
   out_970324675541707578[297] = 0.0;
   out_970324675541707578[298] = 0.0;
   out_970324675541707578[299] = 0.0;
   out_970324675541707578[300] = 0.0;
   out_970324675541707578[301] = 0.0;
   out_970324675541707578[302] = 0.0;
   out_970324675541707578[303] = 0.0;
   out_970324675541707578[304] = 1.0;
   out_970324675541707578[305] = 0.0;
   out_970324675541707578[306] = 0.0;
   out_970324675541707578[307] = 0.0;
   out_970324675541707578[308] = 0.0;
   out_970324675541707578[309] = 0.0;
   out_970324675541707578[310] = 0.0;
   out_970324675541707578[311] = 0.0;
   out_970324675541707578[312] = 0.0;
   out_970324675541707578[313] = 0.0;
   out_970324675541707578[314] = 0.0;
   out_970324675541707578[315] = 0.0;
   out_970324675541707578[316] = 0.0;
   out_970324675541707578[317] = 0.0;
   out_970324675541707578[318] = 0.0;
   out_970324675541707578[319] = 0.0;
   out_970324675541707578[320] = 0.0;
   out_970324675541707578[321] = 0.0;
   out_970324675541707578[322] = 0.0;
   out_970324675541707578[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3520796240295051634) {
   out_3520796240295051634[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3520796240295051634[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3520796240295051634[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3520796240295051634[3] = dt*state[12] + state[3];
   out_3520796240295051634[4] = dt*state[13] + state[4];
   out_3520796240295051634[5] = dt*state[14] + state[5];
   out_3520796240295051634[6] = state[6];
   out_3520796240295051634[7] = state[7];
   out_3520796240295051634[8] = state[8];
   out_3520796240295051634[9] = state[9];
   out_3520796240295051634[10] = state[10];
   out_3520796240295051634[11] = state[11];
   out_3520796240295051634[12] = state[12];
   out_3520796240295051634[13] = state[13];
   out_3520796240295051634[14] = state[14];
   out_3520796240295051634[15] = state[15];
   out_3520796240295051634[16] = state[16];
   out_3520796240295051634[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1118093956191105124) {
   out_1118093956191105124[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1118093956191105124[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1118093956191105124[2] = 0;
   out_1118093956191105124[3] = 0;
   out_1118093956191105124[4] = 0;
   out_1118093956191105124[5] = 0;
   out_1118093956191105124[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1118093956191105124[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1118093956191105124[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1118093956191105124[9] = 0;
   out_1118093956191105124[10] = 0;
   out_1118093956191105124[11] = 0;
   out_1118093956191105124[12] = 0;
   out_1118093956191105124[13] = 0;
   out_1118093956191105124[14] = 0;
   out_1118093956191105124[15] = 0;
   out_1118093956191105124[16] = 0;
   out_1118093956191105124[17] = 0;
   out_1118093956191105124[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1118093956191105124[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1118093956191105124[20] = 0;
   out_1118093956191105124[21] = 0;
   out_1118093956191105124[22] = 0;
   out_1118093956191105124[23] = 0;
   out_1118093956191105124[24] = 0;
   out_1118093956191105124[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1118093956191105124[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1118093956191105124[27] = 0;
   out_1118093956191105124[28] = 0;
   out_1118093956191105124[29] = 0;
   out_1118093956191105124[30] = 0;
   out_1118093956191105124[31] = 0;
   out_1118093956191105124[32] = 0;
   out_1118093956191105124[33] = 0;
   out_1118093956191105124[34] = 0;
   out_1118093956191105124[35] = 0;
   out_1118093956191105124[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1118093956191105124[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1118093956191105124[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1118093956191105124[39] = 0;
   out_1118093956191105124[40] = 0;
   out_1118093956191105124[41] = 0;
   out_1118093956191105124[42] = 0;
   out_1118093956191105124[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1118093956191105124[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1118093956191105124[45] = 0;
   out_1118093956191105124[46] = 0;
   out_1118093956191105124[47] = 0;
   out_1118093956191105124[48] = 0;
   out_1118093956191105124[49] = 0;
   out_1118093956191105124[50] = 0;
   out_1118093956191105124[51] = 0;
   out_1118093956191105124[52] = 0;
   out_1118093956191105124[53] = 0;
   out_1118093956191105124[54] = 0;
   out_1118093956191105124[55] = 0;
   out_1118093956191105124[56] = 0;
   out_1118093956191105124[57] = 1;
   out_1118093956191105124[58] = 0;
   out_1118093956191105124[59] = 0;
   out_1118093956191105124[60] = 0;
   out_1118093956191105124[61] = 0;
   out_1118093956191105124[62] = 0;
   out_1118093956191105124[63] = 0;
   out_1118093956191105124[64] = 0;
   out_1118093956191105124[65] = 0;
   out_1118093956191105124[66] = dt;
   out_1118093956191105124[67] = 0;
   out_1118093956191105124[68] = 0;
   out_1118093956191105124[69] = 0;
   out_1118093956191105124[70] = 0;
   out_1118093956191105124[71] = 0;
   out_1118093956191105124[72] = 0;
   out_1118093956191105124[73] = 0;
   out_1118093956191105124[74] = 0;
   out_1118093956191105124[75] = 0;
   out_1118093956191105124[76] = 1;
   out_1118093956191105124[77] = 0;
   out_1118093956191105124[78] = 0;
   out_1118093956191105124[79] = 0;
   out_1118093956191105124[80] = 0;
   out_1118093956191105124[81] = 0;
   out_1118093956191105124[82] = 0;
   out_1118093956191105124[83] = 0;
   out_1118093956191105124[84] = 0;
   out_1118093956191105124[85] = dt;
   out_1118093956191105124[86] = 0;
   out_1118093956191105124[87] = 0;
   out_1118093956191105124[88] = 0;
   out_1118093956191105124[89] = 0;
   out_1118093956191105124[90] = 0;
   out_1118093956191105124[91] = 0;
   out_1118093956191105124[92] = 0;
   out_1118093956191105124[93] = 0;
   out_1118093956191105124[94] = 0;
   out_1118093956191105124[95] = 1;
   out_1118093956191105124[96] = 0;
   out_1118093956191105124[97] = 0;
   out_1118093956191105124[98] = 0;
   out_1118093956191105124[99] = 0;
   out_1118093956191105124[100] = 0;
   out_1118093956191105124[101] = 0;
   out_1118093956191105124[102] = 0;
   out_1118093956191105124[103] = 0;
   out_1118093956191105124[104] = dt;
   out_1118093956191105124[105] = 0;
   out_1118093956191105124[106] = 0;
   out_1118093956191105124[107] = 0;
   out_1118093956191105124[108] = 0;
   out_1118093956191105124[109] = 0;
   out_1118093956191105124[110] = 0;
   out_1118093956191105124[111] = 0;
   out_1118093956191105124[112] = 0;
   out_1118093956191105124[113] = 0;
   out_1118093956191105124[114] = 1;
   out_1118093956191105124[115] = 0;
   out_1118093956191105124[116] = 0;
   out_1118093956191105124[117] = 0;
   out_1118093956191105124[118] = 0;
   out_1118093956191105124[119] = 0;
   out_1118093956191105124[120] = 0;
   out_1118093956191105124[121] = 0;
   out_1118093956191105124[122] = 0;
   out_1118093956191105124[123] = 0;
   out_1118093956191105124[124] = 0;
   out_1118093956191105124[125] = 0;
   out_1118093956191105124[126] = 0;
   out_1118093956191105124[127] = 0;
   out_1118093956191105124[128] = 0;
   out_1118093956191105124[129] = 0;
   out_1118093956191105124[130] = 0;
   out_1118093956191105124[131] = 0;
   out_1118093956191105124[132] = 0;
   out_1118093956191105124[133] = 1;
   out_1118093956191105124[134] = 0;
   out_1118093956191105124[135] = 0;
   out_1118093956191105124[136] = 0;
   out_1118093956191105124[137] = 0;
   out_1118093956191105124[138] = 0;
   out_1118093956191105124[139] = 0;
   out_1118093956191105124[140] = 0;
   out_1118093956191105124[141] = 0;
   out_1118093956191105124[142] = 0;
   out_1118093956191105124[143] = 0;
   out_1118093956191105124[144] = 0;
   out_1118093956191105124[145] = 0;
   out_1118093956191105124[146] = 0;
   out_1118093956191105124[147] = 0;
   out_1118093956191105124[148] = 0;
   out_1118093956191105124[149] = 0;
   out_1118093956191105124[150] = 0;
   out_1118093956191105124[151] = 0;
   out_1118093956191105124[152] = 1;
   out_1118093956191105124[153] = 0;
   out_1118093956191105124[154] = 0;
   out_1118093956191105124[155] = 0;
   out_1118093956191105124[156] = 0;
   out_1118093956191105124[157] = 0;
   out_1118093956191105124[158] = 0;
   out_1118093956191105124[159] = 0;
   out_1118093956191105124[160] = 0;
   out_1118093956191105124[161] = 0;
   out_1118093956191105124[162] = 0;
   out_1118093956191105124[163] = 0;
   out_1118093956191105124[164] = 0;
   out_1118093956191105124[165] = 0;
   out_1118093956191105124[166] = 0;
   out_1118093956191105124[167] = 0;
   out_1118093956191105124[168] = 0;
   out_1118093956191105124[169] = 0;
   out_1118093956191105124[170] = 0;
   out_1118093956191105124[171] = 1;
   out_1118093956191105124[172] = 0;
   out_1118093956191105124[173] = 0;
   out_1118093956191105124[174] = 0;
   out_1118093956191105124[175] = 0;
   out_1118093956191105124[176] = 0;
   out_1118093956191105124[177] = 0;
   out_1118093956191105124[178] = 0;
   out_1118093956191105124[179] = 0;
   out_1118093956191105124[180] = 0;
   out_1118093956191105124[181] = 0;
   out_1118093956191105124[182] = 0;
   out_1118093956191105124[183] = 0;
   out_1118093956191105124[184] = 0;
   out_1118093956191105124[185] = 0;
   out_1118093956191105124[186] = 0;
   out_1118093956191105124[187] = 0;
   out_1118093956191105124[188] = 0;
   out_1118093956191105124[189] = 0;
   out_1118093956191105124[190] = 1;
   out_1118093956191105124[191] = 0;
   out_1118093956191105124[192] = 0;
   out_1118093956191105124[193] = 0;
   out_1118093956191105124[194] = 0;
   out_1118093956191105124[195] = 0;
   out_1118093956191105124[196] = 0;
   out_1118093956191105124[197] = 0;
   out_1118093956191105124[198] = 0;
   out_1118093956191105124[199] = 0;
   out_1118093956191105124[200] = 0;
   out_1118093956191105124[201] = 0;
   out_1118093956191105124[202] = 0;
   out_1118093956191105124[203] = 0;
   out_1118093956191105124[204] = 0;
   out_1118093956191105124[205] = 0;
   out_1118093956191105124[206] = 0;
   out_1118093956191105124[207] = 0;
   out_1118093956191105124[208] = 0;
   out_1118093956191105124[209] = 1;
   out_1118093956191105124[210] = 0;
   out_1118093956191105124[211] = 0;
   out_1118093956191105124[212] = 0;
   out_1118093956191105124[213] = 0;
   out_1118093956191105124[214] = 0;
   out_1118093956191105124[215] = 0;
   out_1118093956191105124[216] = 0;
   out_1118093956191105124[217] = 0;
   out_1118093956191105124[218] = 0;
   out_1118093956191105124[219] = 0;
   out_1118093956191105124[220] = 0;
   out_1118093956191105124[221] = 0;
   out_1118093956191105124[222] = 0;
   out_1118093956191105124[223] = 0;
   out_1118093956191105124[224] = 0;
   out_1118093956191105124[225] = 0;
   out_1118093956191105124[226] = 0;
   out_1118093956191105124[227] = 0;
   out_1118093956191105124[228] = 1;
   out_1118093956191105124[229] = 0;
   out_1118093956191105124[230] = 0;
   out_1118093956191105124[231] = 0;
   out_1118093956191105124[232] = 0;
   out_1118093956191105124[233] = 0;
   out_1118093956191105124[234] = 0;
   out_1118093956191105124[235] = 0;
   out_1118093956191105124[236] = 0;
   out_1118093956191105124[237] = 0;
   out_1118093956191105124[238] = 0;
   out_1118093956191105124[239] = 0;
   out_1118093956191105124[240] = 0;
   out_1118093956191105124[241] = 0;
   out_1118093956191105124[242] = 0;
   out_1118093956191105124[243] = 0;
   out_1118093956191105124[244] = 0;
   out_1118093956191105124[245] = 0;
   out_1118093956191105124[246] = 0;
   out_1118093956191105124[247] = 1;
   out_1118093956191105124[248] = 0;
   out_1118093956191105124[249] = 0;
   out_1118093956191105124[250] = 0;
   out_1118093956191105124[251] = 0;
   out_1118093956191105124[252] = 0;
   out_1118093956191105124[253] = 0;
   out_1118093956191105124[254] = 0;
   out_1118093956191105124[255] = 0;
   out_1118093956191105124[256] = 0;
   out_1118093956191105124[257] = 0;
   out_1118093956191105124[258] = 0;
   out_1118093956191105124[259] = 0;
   out_1118093956191105124[260] = 0;
   out_1118093956191105124[261] = 0;
   out_1118093956191105124[262] = 0;
   out_1118093956191105124[263] = 0;
   out_1118093956191105124[264] = 0;
   out_1118093956191105124[265] = 0;
   out_1118093956191105124[266] = 1;
   out_1118093956191105124[267] = 0;
   out_1118093956191105124[268] = 0;
   out_1118093956191105124[269] = 0;
   out_1118093956191105124[270] = 0;
   out_1118093956191105124[271] = 0;
   out_1118093956191105124[272] = 0;
   out_1118093956191105124[273] = 0;
   out_1118093956191105124[274] = 0;
   out_1118093956191105124[275] = 0;
   out_1118093956191105124[276] = 0;
   out_1118093956191105124[277] = 0;
   out_1118093956191105124[278] = 0;
   out_1118093956191105124[279] = 0;
   out_1118093956191105124[280] = 0;
   out_1118093956191105124[281] = 0;
   out_1118093956191105124[282] = 0;
   out_1118093956191105124[283] = 0;
   out_1118093956191105124[284] = 0;
   out_1118093956191105124[285] = 1;
   out_1118093956191105124[286] = 0;
   out_1118093956191105124[287] = 0;
   out_1118093956191105124[288] = 0;
   out_1118093956191105124[289] = 0;
   out_1118093956191105124[290] = 0;
   out_1118093956191105124[291] = 0;
   out_1118093956191105124[292] = 0;
   out_1118093956191105124[293] = 0;
   out_1118093956191105124[294] = 0;
   out_1118093956191105124[295] = 0;
   out_1118093956191105124[296] = 0;
   out_1118093956191105124[297] = 0;
   out_1118093956191105124[298] = 0;
   out_1118093956191105124[299] = 0;
   out_1118093956191105124[300] = 0;
   out_1118093956191105124[301] = 0;
   out_1118093956191105124[302] = 0;
   out_1118093956191105124[303] = 0;
   out_1118093956191105124[304] = 1;
   out_1118093956191105124[305] = 0;
   out_1118093956191105124[306] = 0;
   out_1118093956191105124[307] = 0;
   out_1118093956191105124[308] = 0;
   out_1118093956191105124[309] = 0;
   out_1118093956191105124[310] = 0;
   out_1118093956191105124[311] = 0;
   out_1118093956191105124[312] = 0;
   out_1118093956191105124[313] = 0;
   out_1118093956191105124[314] = 0;
   out_1118093956191105124[315] = 0;
   out_1118093956191105124[316] = 0;
   out_1118093956191105124[317] = 0;
   out_1118093956191105124[318] = 0;
   out_1118093956191105124[319] = 0;
   out_1118093956191105124[320] = 0;
   out_1118093956191105124[321] = 0;
   out_1118093956191105124[322] = 0;
   out_1118093956191105124[323] = 1;
}
void h_4(double *state, double *unused, double *out_8937678577139345675) {
   out_8937678577139345675[0] = state[6] + state[9];
   out_8937678577139345675[1] = state[7] + state[10];
   out_8937678577139345675[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7278473568803235778) {
   out_7278473568803235778[0] = 0;
   out_7278473568803235778[1] = 0;
   out_7278473568803235778[2] = 0;
   out_7278473568803235778[3] = 0;
   out_7278473568803235778[4] = 0;
   out_7278473568803235778[5] = 0;
   out_7278473568803235778[6] = 1;
   out_7278473568803235778[7] = 0;
   out_7278473568803235778[8] = 0;
   out_7278473568803235778[9] = 1;
   out_7278473568803235778[10] = 0;
   out_7278473568803235778[11] = 0;
   out_7278473568803235778[12] = 0;
   out_7278473568803235778[13] = 0;
   out_7278473568803235778[14] = 0;
   out_7278473568803235778[15] = 0;
   out_7278473568803235778[16] = 0;
   out_7278473568803235778[17] = 0;
   out_7278473568803235778[18] = 0;
   out_7278473568803235778[19] = 0;
   out_7278473568803235778[20] = 0;
   out_7278473568803235778[21] = 0;
   out_7278473568803235778[22] = 0;
   out_7278473568803235778[23] = 0;
   out_7278473568803235778[24] = 0;
   out_7278473568803235778[25] = 1;
   out_7278473568803235778[26] = 0;
   out_7278473568803235778[27] = 0;
   out_7278473568803235778[28] = 1;
   out_7278473568803235778[29] = 0;
   out_7278473568803235778[30] = 0;
   out_7278473568803235778[31] = 0;
   out_7278473568803235778[32] = 0;
   out_7278473568803235778[33] = 0;
   out_7278473568803235778[34] = 0;
   out_7278473568803235778[35] = 0;
   out_7278473568803235778[36] = 0;
   out_7278473568803235778[37] = 0;
   out_7278473568803235778[38] = 0;
   out_7278473568803235778[39] = 0;
   out_7278473568803235778[40] = 0;
   out_7278473568803235778[41] = 0;
   out_7278473568803235778[42] = 0;
   out_7278473568803235778[43] = 0;
   out_7278473568803235778[44] = 1;
   out_7278473568803235778[45] = 0;
   out_7278473568803235778[46] = 0;
   out_7278473568803235778[47] = 1;
   out_7278473568803235778[48] = 0;
   out_7278473568803235778[49] = 0;
   out_7278473568803235778[50] = 0;
   out_7278473568803235778[51] = 0;
   out_7278473568803235778[52] = 0;
   out_7278473568803235778[53] = 0;
}
void h_10(double *state, double *unused, double *out_1582723877764079468) {
   out_1582723877764079468[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1582723877764079468[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1582723877764079468[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6035275034576510673) {
   out_6035275034576510673[0] = 0;
   out_6035275034576510673[1] = 9.8100000000000005*cos(state[1]);
   out_6035275034576510673[2] = 0;
   out_6035275034576510673[3] = 0;
   out_6035275034576510673[4] = -state[8];
   out_6035275034576510673[5] = state[7];
   out_6035275034576510673[6] = 0;
   out_6035275034576510673[7] = state[5];
   out_6035275034576510673[8] = -state[4];
   out_6035275034576510673[9] = 0;
   out_6035275034576510673[10] = 0;
   out_6035275034576510673[11] = 0;
   out_6035275034576510673[12] = 1;
   out_6035275034576510673[13] = 0;
   out_6035275034576510673[14] = 0;
   out_6035275034576510673[15] = 1;
   out_6035275034576510673[16] = 0;
   out_6035275034576510673[17] = 0;
   out_6035275034576510673[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6035275034576510673[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6035275034576510673[20] = 0;
   out_6035275034576510673[21] = state[8];
   out_6035275034576510673[22] = 0;
   out_6035275034576510673[23] = -state[6];
   out_6035275034576510673[24] = -state[5];
   out_6035275034576510673[25] = 0;
   out_6035275034576510673[26] = state[3];
   out_6035275034576510673[27] = 0;
   out_6035275034576510673[28] = 0;
   out_6035275034576510673[29] = 0;
   out_6035275034576510673[30] = 0;
   out_6035275034576510673[31] = 1;
   out_6035275034576510673[32] = 0;
   out_6035275034576510673[33] = 0;
   out_6035275034576510673[34] = 1;
   out_6035275034576510673[35] = 0;
   out_6035275034576510673[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6035275034576510673[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6035275034576510673[38] = 0;
   out_6035275034576510673[39] = -state[7];
   out_6035275034576510673[40] = state[6];
   out_6035275034576510673[41] = 0;
   out_6035275034576510673[42] = state[4];
   out_6035275034576510673[43] = -state[3];
   out_6035275034576510673[44] = 0;
   out_6035275034576510673[45] = 0;
   out_6035275034576510673[46] = 0;
   out_6035275034576510673[47] = 0;
   out_6035275034576510673[48] = 0;
   out_6035275034576510673[49] = 0;
   out_6035275034576510673[50] = 1;
   out_6035275034576510673[51] = 0;
   out_6035275034576510673[52] = 0;
   out_6035275034576510673[53] = 1;
}
void h_13(double *state, double *unused, double *out_6175439981896590559) {
   out_6175439981896590559[0] = state[3];
   out_6175439981896590559[1] = state[4];
   out_6175439981896590559[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7955996679573983037) {
   out_7955996679573983037[0] = 0;
   out_7955996679573983037[1] = 0;
   out_7955996679573983037[2] = 0;
   out_7955996679573983037[3] = 1;
   out_7955996679573983037[4] = 0;
   out_7955996679573983037[5] = 0;
   out_7955996679573983037[6] = 0;
   out_7955996679573983037[7] = 0;
   out_7955996679573983037[8] = 0;
   out_7955996679573983037[9] = 0;
   out_7955996679573983037[10] = 0;
   out_7955996679573983037[11] = 0;
   out_7955996679573983037[12] = 0;
   out_7955996679573983037[13] = 0;
   out_7955996679573983037[14] = 0;
   out_7955996679573983037[15] = 0;
   out_7955996679573983037[16] = 0;
   out_7955996679573983037[17] = 0;
   out_7955996679573983037[18] = 0;
   out_7955996679573983037[19] = 0;
   out_7955996679573983037[20] = 0;
   out_7955996679573983037[21] = 0;
   out_7955996679573983037[22] = 1;
   out_7955996679573983037[23] = 0;
   out_7955996679573983037[24] = 0;
   out_7955996679573983037[25] = 0;
   out_7955996679573983037[26] = 0;
   out_7955996679573983037[27] = 0;
   out_7955996679573983037[28] = 0;
   out_7955996679573983037[29] = 0;
   out_7955996679573983037[30] = 0;
   out_7955996679573983037[31] = 0;
   out_7955996679573983037[32] = 0;
   out_7955996679573983037[33] = 0;
   out_7955996679573983037[34] = 0;
   out_7955996679573983037[35] = 0;
   out_7955996679573983037[36] = 0;
   out_7955996679573983037[37] = 0;
   out_7955996679573983037[38] = 0;
   out_7955996679573983037[39] = 0;
   out_7955996679573983037[40] = 0;
   out_7955996679573983037[41] = 1;
   out_7955996679573983037[42] = 0;
   out_7955996679573983037[43] = 0;
   out_7955996679573983037[44] = 0;
   out_7955996679573983037[45] = 0;
   out_7955996679573983037[46] = 0;
   out_7955996679573983037[47] = 0;
   out_7955996679573983037[48] = 0;
   out_7955996679573983037[49] = 0;
   out_7955996679573983037[50] = 0;
   out_7955996679573983037[51] = 0;
   out_7955996679573983037[52] = 0;
   out_7955996679573983037[53] = 0;
}
void h_14(double *state, double *unused, double *out_7647296818654008667) {
   out_7647296818654008667[0] = state[6];
   out_7647296818654008667[1] = state[7];
   out_7647296818654008667[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7205029648566831309) {
   out_7205029648566831309[0] = 0;
   out_7205029648566831309[1] = 0;
   out_7205029648566831309[2] = 0;
   out_7205029648566831309[3] = 0;
   out_7205029648566831309[4] = 0;
   out_7205029648566831309[5] = 0;
   out_7205029648566831309[6] = 1;
   out_7205029648566831309[7] = 0;
   out_7205029648566831309[8] = 0;
   out_7205029648566831309[9] = 0;
   out_7205029648566831309[10] = 0;
   out_7205029648566831309[11] = 0;
   out_7205029648566831309[12] = 0;
   out_7205029648566831309[13] = 0;
   out_7205029648566831309[14] = 0;
   out_7205029648566831309[15] = 0;
   out_7205029648566831309[16] = 0;
   out_7205029648566831309[17] = 0;
   out_7205029648566831309[18] = 0;
   out_7205029648566831309[19] = 0;
   out_7205029648566831309[20] = 0;
   out_7205029648566831309[21] = 0;
   out_7205029648566831309[22] = 0;
   out_7205029648566831309[23] = 0;
   out_7205029648566831309[24] = 0;
   out_7205029648566831309[25] = 1;
   out_7205029648566831309[26] = 0;
   out_7205029648566831309[27] = 0;
   out_7205029648566831309[28] = 0;
   out_7205029648566831309[29] = 0;
   out_7205029648566831309[30] = 0;
   out_7205029648566831309[31] = 0;
   out_7205029648566831309[32] = 0;
   out_7205029648566831309[33] = 0;
   out_7205029648566831309[34] = 0;
   out_7205029648566831309[35] = 0;
   out_7205029648566831309[36] = 0;
   out_7205029648566831309[37] = 0;
   out_7205029648566831309[38] = 0;
   out_7205029648566831309[39] = 0;
   out_7205029648566831309[40] = 0;
   out_7205029648566831309[41] = 0;
   out_7205029648566831309[42] = 0;
   out_7205029648566831309[43] = 0;
   out_7205029648566831309[44] = 1;
   out_7205029648566831309[45] = 0;
   out_7205029648566831309[46] = 0;
   out_7205029648566831309[47] = 0;
   out_7205029648566831309[48] = 0;
   out_7205029648566831309[49] = 0;
   out_7205029648566831309[50] = 0;
   out_7205029648566831309[51] = 0;
   out_7205029648566831309[52] = 0;
   out_7205029648566831309[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4879993572104015613) {
  err_fun(nom_x, delta_x, out_4879993572104015613);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5769934291367571204) {
  inv_err_fun(nom_x, true_x, out_5769934291367571204);
}
void pose_H_mod_fun(double *state, double *out_970324675541707578) {
  H_mod_fun(state, out_970324675541707578);
}
void pose_f_fun(double *state, double dt, double *out_3520796240295051634) {
  f_fun(state,  dt, out_3520796240295051634);
}
void pose_F_fun(double *state, double dt, double *out_1118093956191105124) {
  F_fun(state,  dt, out_1118093956191105124);
}
void pose_h_4(double *state, double *unused, double *out_8937678577139345675) {
  h_4(state, unused, out_8937678577139345675);
}
void pose_H_4(double *state, double *unused, double *out_7278473568803235778) {
  H_4(state, unused, out_7278473568803235778);
}
void pose_h_10(double *state, double *unused, double *out_1582723877764079468) {
  h_10(state, unused, out_1582723877764079468);
}
void pose_H_10(double *state, double *unused, double *out_6035275034576510673) {
  H_10(state, unused, out_6035275034576510673);
}
void pose_h_13(double *state, double *unused, double *out_6175439981896590559) {
  h_13(state, unused, out_6175439981896590559);
}
void pose_H_13(double *state, double *unused, double *out_7955996679573983037) {
  H_13(state, unused, out_7955996679573983037);
}
void pose_h_14(double *state, double *unused, double *out_7647296818654008667) {
  h_14(state, unused, out_7647296818654008667);
}
void pose_H_14(double *state, double *unused, double *out_7205029648566831309) {
  H_14(state, unused, out_7205029648566831309);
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
