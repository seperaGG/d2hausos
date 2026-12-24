#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\UNIT\\UnitSnd.cpp"
#include "../D2Client.h"
#define D2UNITINFO		D2CMPUNITINFO_
#define D2CELCONTEXT	D2CMPCELCONTEXT_
#include "../D2Cmp.h"
#undef D2UNITINFO
#undef D2CELCONTEXT
#include "D2Macros.h"

UNITSNDHITCLASS sgatHitClassSounds[NUM_EHITCLASSES] =
{
	{ 0, 0 },
	{ 238, 6 },
	{ 249, 6 },
	{ 255, 6 },
	{ 261, 8 },
	{ 267, 8 },
	{ 273, 6 },
	{ 279, 8 },
	{ 255, 6 },
	{ 285, 6 },
	{ 0, 0 },
	{ 0, 0 },
	{ 0, 0 },
	{ 0, 0 },
};

static UNITSNDMONSTER sgatUnitSndMonsters[108] =
{
	{
		426, 291, 0, 5, 70, 180, 426, 291, 0, 5, 70, 180, 430, 434, 2, 1, 0, 0, 0, 0,
		0, 2259, 2, 0, 100, 0, 150, 0, 3534,
	},
	{
		444, 242, 0, 4, 100, 180, 444, 242, 0, 4, 100, 180, 449, 455, 2, 1, 0, 0, 0, 0,
		2169, 0, 2, 0, 100, 460, 150,
	},
	{
		469, 0, 0, 0, 100, 255, 489, 0, 0, 0, 100, 255, 474, 480, 2, 1, 0, 486, 0, 0, 0,
		869, 2, 0, 100, 0, 150,
	},
	{
		509, 279, 0, 7, 70, 190, 509, 255, 0, 5, 70, 190, 514, 518, 2, 1, 0, 0, 0, 0,
		2129, 0, 2, 0, 100, 522, 150,
	},
	{
		492, 0, 0, 0, 100, 255, 508, 0, 0, 0, 100, 255, 496, 500, 2, 1, 0, 0, 0, 0, 2209,
		0, 2, 0, 100, 504, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 526, 530, 2, 1, 531, 0, 0, 0, 2169, 0, 2,
		0, 100, 0, 150, 0, 3536,
	},
	{
		535, 0, 0, 0, 100, 255, 535, 0, 0, 0, 100, 255, 539, 546, 0, 0, 557, 0, 0, 0,
		2129, 551, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1298, 1878, 0, 0, 1326, 0, 0, 0, 0, 0, 0, 0,
		100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 560, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150, 559,
	},
	{
		562, 255, 5, 7, 70, 180, 562, 255, 5, 7, 70, 180, 568, 574, 2, 1, 0, 0, 0, 0,
		2169, 0, 2, 0, 100, 579, 150,
	},
	{
		562, 279, 5, 7, 70, 180, 562, 279, 5, 7, 70, 180, 568, 574, 2, 1, 0, 0, 0, 0,
		2169, 0, 2, 0, 100, 579, 150,
	},
	{
		0, 301, 0, 0, 100, 255, 0, 301, 0, 0, 100, 255, 568, 574, 2, 1, 0, 0, 0, 0, 2169,
		0, 2, 0, 100, 579, 150,
	},
	{
		585, 255, 5, 7, 70, 180, 585, 255, 5, 7, 70, 180, 590, 595, 2, 1, 0, 0, 0, 0,
		2169, 0, 2, 0, 100, 0, 150, 0, 3538,
	},
	{
		598, 291, 0, 6, 100, 120, 598, 291, 0, 10, 100, 120, 604, 610, 2, 0, 0, 0,
		619, 631, 2209, 0, 2, 0, 100, 613, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 621, 2, 1, 0, 0, 0, 0, 0, 0, 2, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 2263, 884, 2, 1, 0, 0, 0, 0, 2169, 0, 2, 0,
		100, 0, 150, 880,
	},
	{
		633, 291, 0, 5, 100, 120, 633, 291, 0, 5, 100, 120, 638, 642, 2, 1, 0, 0, 0, 0,
		0, 643, 1, 6, 100, 0, 150, 0, 3542,
	},
	{
		1343, 1349, 2, 4, 100, 255, 1343, 1349, 2, 4, 100, 255, 1360, 1366, 2, 1, 0, 0, 0, 0,
		2129, 0, 3, 0, 100, 1372, 150,
	},
	{ 647, 238, 0, 5, 60, 160, 647, 238, 0, 5, 60, 160, 652, 657, 2, 1, 696, 670, 0, 0, 2129, 0, 2, 0, 100, 664, 300, 0, 0, 674,  },
	{
		679, 238, 3, 7, 70, 160, 679, 238, 3, 7, 70, 160, 683, 687, 2, 1, 695, 0, 0,
		0, 2129, 0, 2, 0, 100, 691, 300,
	},
	{
		698, 0, 0, 0, 100, 255, 698, 0, 0, 0, 100, 255, 702, 706, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 0, 150, 719,
	},
	{
		720, 0, 0, 0, 100, 255, 720, 0, 0, 0, 100, 255, 726, 731, 2, 1, 0, 0, 0, 0, 0,
		2249, 1, 0, 100, 736, 150,
	},
	{
		0, 0, 0, 10, 100, 255, 0, 0, 0, 10, 100, 255, 0, 739, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0,
		100, 0, 150,
	},
	{ 742, 255, 5, 8, 70, 190, 742, 255, 5, 8, 70, 190, 746, 750, 2, 1, 0, 0, 0, 0, 2169, 0, 2, 0, 100, 0, 150,  },
	{
		813, 267, 0, 4, 100, 190, 845, 0, 0, 0, 100, 255, 818, 824, 2, 1, 835, 839,
		840, 0, 2209, 2253, 2, 0, 100, 829, 150,
	},
	{ 857, 238, 0, 5, 70, 120, 857, 238, 0, 5, 70, 120, 861, 865, 2, 1, 0, 0, 0, 0, 0, 869, 2, 0, 100, 0, 150,  },
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 877, 2, 1, 874, 0, 0, 0, 0, 0, 0, 0,
		100, 0, 150, 873,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 884, 2, 1, 0, 880, 0, 0, 0, 0, 0, 0,
		100, 0, 150, 1997,
	},
	{
		895, 0, 0, 0, 100, 255, 895, 0, 0, 0, 100, 255, 899, 903, 2, 1, 0, 0, 0, 0, 2169,
		0, 2, 0, 100, 0, 150, 0, 3544,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 906, 2, 1, 0, 0, 0, 0, 0, 0, 2, 0, 100, 0,
		150, 905,
	},
	{ 909, 238, 0, 5, 70, 120, 909, 238, 0, 5, 70, 120, 919, 923, 2, 1, 909, 0, 0, 0, 2129, 0, 2, 0, 100, 928, 300,  },
	{
		933, 0, 0, 0, 100, 255, 933, 0, 0, 0, 100, 255, 0, 937, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0,
		100, 0, 150,
	},
	{ 942, 261, 6, 8, 80, 180, 942, 261, 6, 8, 80, 180, 948, 954, 2, 1, 0, 0, 0, 0, 2209, 0, 2, 0, 100, 959, 150,  },
	{
		964, 0, 0, 0, 100, 255, 964, 0, 0, 0, 100, 255, 968, 972, 2, 1, 0, 0, 0, 0, 0, 0, 2,
		0, 100, 0, 150, 973, 3546,
	},
	{
		978, 261, 0, 6, 100, 190, 978, 261, 0, 6, 100, 190, 984, 988, 2, 1, 0, 0, 0, 0,
		2169, 0, 2, 0, 100, 993, 150,
	},
	{
		998, 0, 0, 0, 100, 255, 998, 0, 0, 0, 100, 255, 1008, 1013, 2, 1, 1003, 0, 0, 0, 0,
		0, 0, 0, 100, 0, 150, 1017,
	},
	{ 1018, 0, 0, 0, 100, 255, 1018, 0, 0, 0, 100, 255, 1024, 1029, 2, 1, 0, 0, 0, 0, 2129, 0, 2, 0, 100, 1033, 300,  },
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1036, 2, 1, 1968, 0, 0, 0, 0, 0, 0, 0,
		100, 0, 150,
	},
	{ 0, 255, 0, 6, 100, 190, 0, 255, 0, 6, 100, 190, 1298, 1305, 0, 0, 1326, 0, 0, 0, 2129, 1316, 2, 0, 100, 0, 150,  },
	{
		0, 1322, 0, 0, 100, 255, 0, 1322, 0, 0, 100, 255, 1298, 1305, 0, 0, 1326, 0, 0, 0,
		2129, 1316, 2, 0, 100, 0, 150,
	},
	{
		1037, 249, 0, 12, 60, 160, 1037, 249, 0, 12, 60, 160, 1041, 1045, 2, 1, 0, 0, 0,
		0, 2169, 0, 2, 0, 100, 1049, 150,
	},
	{
		0, 0, 0, 10, 100, 255, 0, 0, 0, 10, 100, 255, 1041, 1045, 2, 1, 0, 0, 0, 0, 2169, 0, 2,
		0, 100, 1049, 150,
	},
	{ 1054, 261, 0, 4, 80, 120, 1054, 261, 0, 4, 80, 120, 1060, 1065, 2, 1, 0, 0, 0, 0, 2209, 2256, 2, 0, 100, 1070, 150,  },
	{ 1074, 238, 0, 5, 60, 160, 1074, 238, 0, 5, 60, 160, 1080, 1086, 2, 1, 696, 0, 0, 0, 2129, 0, 2, 0, 100, 1092, 600,  },
	{ 1098, 0, 0, 0, 100, 100, 1098, 0, 0, 0, 100, 100, 1080, 1086, 2, 1, 696, 0, 0, 0, 2129, 0, 2, 0, 100, 0, 150,  },
	{ 1125, 0, 0, 5, 60, 255, 1125, 0, 0, 5, 60, 255, 1108, 1113, 2, 1, 695, 0, 0, 0, 2129, 0, 2, 0, 100, 1119, 300,  },
	{
		813, 267, 0, 4, 100, 190, 845, 0, 0, 0, 100, 255, 818, 824, 2, 1, 835, 839,
		840, 0, 2209, 2253, 2, 0, 100, 829, 150, 0, 3548,
	},
	{
		1131, 0, 0, 0, 100, 255, 1131, 0, 3, 0, 100, 255, 1136, 1140, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1144, 150,
	},
	{
		1158, 0, 0, 0, 100, 255, 1158, 0, 0, 0, 100, 255, 1164, 1170, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1174, 150,
	},
	{
		1185, 0, 0, 0, 100, 255, 1185, 0, 0, 0, 100, 255, 1191, 1197, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1203, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1209, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 100,
		1213, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1164, 1221, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0,
		100, 0, 150,
	},
	{ 1232, 255, 0, 5, 100, 190, 1232, 255, 0, 5, 100, 190, 1238, 1243, 2, 1, 0, 0, 0, 0, 2169, 0, 2, 0, 100, 1248, 150,  },
	{
		1254, 0, 10, 0, 100, 255, 1254, 0, 10, 0, 100, 255, 1258, 1262, 2, 1, 0, 0, 0, 0, 0,
		0, 0, 0, 100, 0, 150, 1270,
	},
	{
		1277, 0, 0, 0, 100, 255, 1271, 0, 3, 0, 100, 255, 1283, 1289, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1295, 150,
	},
	{ 0, 255, 0, 6, 100, 190, 0, 255, 0, 6, 100, 190, 1298, 1305, 0, 0, 1326, 0, 0, 0, 2129, 1310, 2, 0, 100, 0, 150,  },
	{ 0, 301, 0, 4, 100, 255, 0, 301, 0, 4, 100, 255, 1298, 1305, 0, 0, 1326, 0, 0, 0, 2129, 1310, 2, 0, 100, 0, 150,  },
	{
		0, 1322, 0, 0, 100, 255, 0, 1322, 0, 0, 100, 255, 1298, 1305, 0, 0, 1326, 0, 0, 0,
		2129, 1310, 2, 0, 100, 0, 150,
	},
	{
		1330, 267, 0, 2, 80, 170, 1330, 267, 0, 2, 80, 170, 1336, 1340, 2, 1, 0, 0, 0, 0,
		2209, 0, 2, 0, 100, 1341, 150, 0, 3550,
	},
	{
		0, 0, 0, 7, 100, 190, 0, 0, 0, 7, 100, 190, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150, 2000,
	},
	{
		1330, 267, 0, 2, 80, 170, 1330, 267, 0, 2, 80, 170, 1336, 1340, 2, 1, 0, 0, 0, 0,
		2209, 0, 2, 0, 100, 1341, 150,
	},
	{
		1378, 0, 0, 0, 100, 255, 1390, 0, 0, 0, 100, 255, 1382, 1386, 5, 4, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1394, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2010, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1398, 1402, 2, 1, 0, 0, 0, 0, 2169, 0, 2, 0,
		100, 0, 150, 0, 3552,
	},
	{
		1403, 0, 0, 4, 100, 255, 1403, 0, 0, 4, 100, 255, 1407, 1407, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 0, 150, 1412,
	},
	{
		1413, 0, 0, 0, 100, 255, 1413, 0, 0, 0, 100, 255, 1418, 1422, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 0, 150,
	},
	{
		1432, 0, 0, 0, 100, 255, 1432, 0, 0, 0, 100, 255, 1437, 1442, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1447, 150,
	},
	{ 1456, 261, 0, 3, 80, 120, 1456, 261, 0, 7, 80, 120, 1460, 1464, 2, 1, 0, 0, 0, 0, 2209, 2256, 2, 0, 100, 1468, 300,  },
	{
		1471, 0, 6, 0, 100, 255, 1471, 0, 6, 0, 100, 255, 1476, 1485, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1489, 150,
	},
	{
		1471, 0, 6, 0, 100, 255, 1471, 0, 6, 0, 100, 255, 1476, 1480, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1489, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1493, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150,
	},
	{ 1496, 255, 4, 8, 90, 120, 1496, 255, 4, 8, 90, 120, 1500, 1504, 2, 1, 0, 0, 0, 0, 2209, 0, 2, 0, 100, 1508, 150,  },
	{
		1766, 279, 4, 8, 100, 255, 1766, 279, 4, 8, 100, 255, 1770, 1775, 2, 1, 0, 0, 0, 0,
		2169, 0, 2, 0, 100, 0, 150, 1765,
	},
	{
		1512, 0, 0, 0, 100, 255, 1512, 0, 0, 0, 100, 255, 1516, 1520, 2, 1, 1529, 0, 0, 0, 0,
		0, 0, 0, 100, 1525, 150,
	},
	{
		1530, 0, 8, 0, 100, 255, 1530, 0, 8, 0, 100, 255, 1535, 1540, 2, 1, 0, 0, 0, 0, 2129,
		1545, 2, 0, 15, 0, 150,
	},
	{
		1550, 255, 0, 7, 100, 190, 1550, 255, 0, 7, 100, 190, 1555, 1560, 2, 1, 1569, 0, 0,
		0, 0, 2249, 2, 3, 100, 1564, 150,
	},
	{ 1573, 0, 0, 0, 100, 255, 1573, 0, 0, 0, 100, 255, 1578, 1584, 2, 1, 0, 0, 0, 0, 0, 1594, 1, 0, 100, 1589, 300,  },
	{
		1600, 0, 0, 0, 100, 255, 1600, 0, 0, 0, 100, 255, 1604, 1608, 2, 1, 1612, 1616, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 1620,
	},
	{
		1621, 0, 0, 0, 100, 255, 1621, 0, 0, 0, 100, 255, 1626, 1632, 2, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 100, 1636, 150,
	},
	{ 1641, 242, 0, 3, 60, 180, 1641, 242, 0, 6, 60, 180, 1645, 1649, 2, 1, 0, 0, 0, 0, 2209, 0, 2, 0, 100, 1653, 150,  },
	{
		1657, 255, 0, 5, 80, 160, 1657, 255, 0, 5, 80, 160, 1661, 1665, 2, 1, 0, 0, 0, 0,
		2169, 0, 2, 0, 100, 1669, 150,
	},
	{ 1686, 255, 0, 5, 80, 160, 1686, 255, 0, 5, 80, 160, 1678, 1682, 2, 1, 1673, 0, 0, 0, 2169, 1698, 2, 0, 10, 1698, 300,  },
	{ 1686, 255, 0, 7, 80, 160, 1686, 255, 0, 3, 80, 160, 1690, 1694, 2, 1, 0, 0, 0, 0, 2169, 0, 2, 0, 100, 1698, 300,  },
	{ 1702, 0, 0, 0, 100, 255, 1702, 0, 0, 0, 100, 255, 1708, 1714, 2, 1, 1726, 0, 0, 0, 2129, 0, 2, 0, 100, 1718, 300,  },
	{ 1702, 0, 0, 0, 100, 255, 1702, 0, 0, 0, 100, 255, 1708, 1714, 2, 1, 1726, 0, 0, 0, 2129, 0, 2, 0, 100, 1723, 300,  },
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 2091,
		600,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2097, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 2101, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 2107,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2117, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2121, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2125, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 558, 0, 0, 0, 2169, 0, 2, 0,
		100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 597, 2, 1, 0, 0, 0, 0, 2209, 0, 2, 0,
		100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 632, 0, 0, 0, 2169, 0, 2, 0,
		100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 697, 0, 0, 0, 2169, 0, 2, 0,
		100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 856, 908, 0, 0, 2169, 0, 2, 0,
		100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 907, 908, 0, 0, 2169, 0, 2, 0,
		100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0, 2129, 0, 2, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0, 2169, 0, 2, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0, 2209, 0, 2, 0, 100, 0,
		150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1152, 1156, 0, 0, 0, 0, 0, 0, 2169, 0, 2, 0,
		100, 0, 150,
	},
	{ 0, 279, 0, 8, 100, 255, 0, 279, 0, 8, 100, 255, 849, 853, 0, 0, 0, 0, 0, 0, 2169, 0, 2, 0, 100, 0, 150,  },
	{
		757, 0, 0, 0, 100, 255, 757, 0, 0, 0, 100, 255, 761, 765, 0, 0, 766, 0, 0, 0,
		2209, 767, 2, 0, 100, 0, 150,
	},
	{
		771, 0, 0, 0, 100, 255, 771, 0, 0, 0, 100, 255, 775, 779, 0, 0, 780, 0, 0, 0,
		2209, 781, 2, 0, 100, 0, 150,
	},
	{
		785, 0, 0, 0, 100, 255, 785, 0, 0, 0, 100, 255, 789, 793, 0, 0, 794, 0, 0, 0,
		2209, 795, 2, 0, 100, 0, 150, 1997,
	},
	{
		799, 0, 0, 0, 100, 255, 799, 0, 0, 0, 100, 255, 803, 807, 0, 0, 808, 0, 0, 0,
		2209, 809, 2, 0, 100, 0, 150,
	},
	{ 0, 273, 0, 5, 100, 255, 0, 273, 0, 5, 100, 255, 888, 892, 0, 0, 0, 0, 0, 0, 2169, 0, 2, 0, 100, 0, 150,  },
};
static UNITSNDOBJECT sgatUnitSndObjects[95] =
{
	{ { 0 }, 1955, 8 },
	{ { 0, 0, 1956 } },
	{ { 0, 2068 } },
	{ { 0, 1957 } },
	{ { 0, 0, 0, 465 } },
	{ { 0, 0, 0, 466 } },
	{ { 0, 0, 0, 468 } },
	{ { 0, 1958 } },
	{ { 0, 1963 } },
	{ { 0 }, 1964, 8 },
	{ { 0 }, 1997, 1, 1997, 2 },
	{ { 0, 0, 1965 } },
	{ { 0 }, 1997, 8 },
	{ { 0 }, 1967, 8 },
	{ { 0 }, 1997, 2 },
	{ { 0 }, 1997 },
	{ { 0, 400, 401, 402, 403, 404 } },
	{ { 0, 0, 0, 0, 0, 0, 405 } },
	{ { 0, 4 } },
	{ { 0, 1968 } },
	{ { 0, 1969 } },
	{ { 0, 1970 } },
	{ { 0, 0, 1970 } },
	{ { 0, 1971 } },
	{ { 0, 1972 } },
	{ { 0, 1975 } },
	{ { 0, 1977 } },
	{ { 0, 394 } },
	{ { 0, 1978 } },
	{ { 0, 1979 }, 1980, 2 },
	{ { 1992, 1991 } },
	{ { 0, 1981 } },
	{ { 1983, 0, 1982 } },
	{ { 0, 1984 }, 1985, 2 },
	{ { 1987, 0, 1986 } },
	{ { 0, 1988, 0, 1988 } },
	{ { 0, 1989, 0, 1989 } },
	{ { 1990, 1990 } },
	{ { 1992, 0, 1991 } },
	{ { 0, 1993 } },
	{ { 0, 1994 }, 1995 },
	{ { 0 }, 1999, 2 },
	{ { 0, 2002 } },
	{ { 0 }, 2006, 8 },
	{ { 0, 2058 } },
	{ { 0 }, 1996, 8 },
	{ { 0, 2007, 0, 2008 } },
	{ { 0 }, 2009, 1, 2009, 2 },
	{ { 0, 2013 } },
	{ { 0, 2016 } },
	{ { 0 }, 1998, 8 },
	{ { 0, 28 } },
	{ { 0, 1310 } },
	{ { 0 }, 38, 8 },
	{ { 0, 2024 } },
	{ { 0, 0, 2017 } },
	{ { 0, 1966 } },
	{ { 0 }, 559, 8 },
	{ { 0, 2019 } },
	{ { 0 }, 2022, 8 },
	{ { 0, 2023 } },
	{ { 0, 2026 } },
	{ { 0, 2027 } },
	{ { 0, 2028 } },
	{ { 0, 2029 } },
	{ { 0, 2030 } },
	{ { 0, 2031 } },
	{ { 0, 2032 } },
	{ { 0, 2033 }, 2034 },
	{ { 0, 2002 } },
	{ { 0, 2035 } },
	{ { 0, 2040 } },
	{ { 0, 2041 } },
	{ { 0, 2042 } },
	{ { 0, 2043 } },
	{ { 0, 2044 } },
	{ { 0, 2045 } },
	{ { 0, 2046 } },
	{ { 0, 2047 } },
	{ { 0, 2048 } },
	{ { 0, 2049 } },
	{ { 0, 2050 } },
	{ { 0, 1480, 0, 0, 0, 1480 } },
	{ { 0, 2051 } },
	{ { 0, 2052 } },
	{ { 0, 2053 }, 38, 2 },
	{ { 0 }, 2054, 8 },
	{ { 0, 2055 } },
	{ { 0 }, 2001, 8 },
	{ { 0, 2056 } },
	{ { 0, 2059 } },
	{ { 0, 0, 39 }, 42, 1 },
	{ { 0, 2065 } },
	{ { 0, 0, 2066 } },
	{ { 0, 2067, 2067 } },
};
static UNITSNDOBJECT *sgaptUnitSndObjects[410] =
{
	NULL, &sgatUnitSndObjects[19],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[19],
	&sgatUnitSndObjects[90],
	&sgatUnitSndObjects[22],
	&sgatUnitSndObjects[22],
	&sgatUnitSndObjects[2],
	&sgatUnitSndObjects[87],
	&sgatUnitSndObjects[90], NULL,
	&sgatUnitSndObjects[3],
	&sgatUnitSndObjects[45],
	&sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34],
	&sgatUnitSndObjects[38],
	&sgatUnitSndObjects[38],
	&sgatUnitSndObjects[18],
	&sgatUnitSndObjects[18],
	&sgatUnitSndObjects[18],
	&sgatUnitSndObjects[18],
	&sgatUnitSndObjects[18],
	&sgatUnitSndObjects[18],
	&sgatUnitSndObjects[32],
	&sgatUnitSndObjects[32],
	&sgatUnitSndObjects[32],
	&sgatUnitSndObjects[46],
	&sgatUnitSndObjects[30],
	&sgatUnitSndObjects[49],
	&sgatUnitSndObjects[12], NULL, NULL, NULL, NULL, NULL, NULL, NULL,
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[10], NULL, NULL, NULL, NULL, NULL, NULL,
	&sgatUnitSndObjects[2],
	&sgatUnitSndObjects[32],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[19],
	&sgatUnitSndObjects[19],
	&sgatUnitSndObjects[90],
	&sgatUnitSndObjects[19], NULL, NULL,
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[25],
	&sgatUnitSndObjects[25],
	&sgatUnitSndObjects[89],
	&sgatUnitSndObjects[89],
	&sgatUnitSndObjects[17],
	&sgatUnitSndObjects[38],
	&sgatUnitSndObjects[38],
	&sgatUnitSndObjects[38],
	&sgatUnitSndObjects[59],
	&sgatUnitSndObjects[59], NULL, NULL, NULL, NULL, NULL, NULL, NULL,
	&sgatUnitSndObjects[38],
	&sgatUnitSndObjects[38], NULL,
	&sgatUnitSndObjects[61], NULL,
	&sgatUnitSndObjects[19], NULL, NULL,
	&sgatUnitSndObjects[9],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[19], NULL,
	&sgatUnitSndObjects[37],
	&sgatUnitSndObjects[37],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[90],
	&sgatUnitSndObjects[90],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[63],
	&sgatUnitSndObjects[37],
	&sgatUnitSndObjects[37],
	&sgatUnitSndObjects[31],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[43],
	&sgatUnitSndObjects[1],
	&sgatUnitSndObjects[1],
	&sgatUnitSndObjects[93],
	&sgatUnitSndObjects[93],
	&sgatUnitSndObjects[55],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[4],
	&sgatUnitSndObjects[94],
	&sgatUnitSndObjects[5],
	&sgatUnitSndObjects[94],
	&sgatUnitSndObjects[6],
	&sgatUnitSndObjects[94],
	&sgatUnitSndObjects[68],
	&sgatUnitSndObjects[88], NULL,
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[61], NULL, NULL,
	&sgatUnitSndObjects[64],
	&sgatUnitSndObjects[65],
	&sgatUnitSndObjects[73],
	&sgatUnitSndObjects[70],
	&sgatUnitSndObjects[75],
	&sgatUnitSndObjects[74],
	&sgatUnitSndObjects[35],
	&sgatUnitSndObjects[94],
	&sgatUnitSndObjects[91],
	&sgatUnitSndObjects[94],
	&sgatUnitSndObjects[64], NULL, NULL, NULL,
	&sgatUnitSndObjects[94],
	&sgatUnitSndObjects[94],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[90],
	&sgatUnitSndObjects[90],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[85], NULL, NULL,
	&sgatUnitSndObjects[53],
	&sgatUnitSndObjects[31],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[84],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[84],
	&sgatUnitSndObjects[41],
	&sgatUnitSndObjects[41],
	&sgatUnitSndObjects[41],
	&sgatUnitSndObjects[64],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[52],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[83],
	&sgatUnitSndObjects[83],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[25],
	&sgatUnitSndObjects[11],
	&sgatUnitSndObjects[11],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[23],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[76],
	&sgatUnitSndObjects[77],
	&sgatUnitSndObjects[78],
	&sgatUnitSndObjects[79],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[86],
	&sgatUnitSndObjects[87],
	&sgatUnitSndObjects[71],
	&sgatUnitSndObjects[71],
	&sgatUnitSndObjects[44],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[62], NULL,
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[80],
	&sgatUnitSndObjects[81],
	&sgatUnitSndObjects[76],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[37],
	&sgatUnitSndObjects[7],
	&sgatUnitSndObjects[7], NULL, NULL,
	&sgatUnitSndObjects[13], NULL, NULL, NULL, NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[24],
	&sgatUnitSndObjects[24],
	&sgatUnitSndObjects[70],
	&sgatUnitSndObjects[64], NULL,
	&sgatUnitSndObjects[36],
	&sgatUnitSndObjects[36],
	&sgatUnitSndObjects[36],
	&sgatUnitSndObjects[64],
	&sgatUnitSndObjects[65],
	&sgatUnitSndObjects[72],
	&sgatUnitSndObjects[36],
	&sgatUnitSndObjects[36],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[14],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[20],
	&sgatUnitSndObjects[58],
	&sgatUnitSndObjects[15],
	&sgatUnitSndObjects[58],
	&sgatUnitSndObjects[8],
	&sgatUnitSndObjects[8],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[27], NULL,
	&sgatUnitSndObjects[47], NULL, NULL, NULL, NULL, NULL, NULL,
	&sgatUnitSndObjects[69],
	&sgatUnitSndObjects[66],
	&sgatUnitSndObjects[44], NULL, NULL, NULL, NULL,
	&sgatUnitSndObjects[48], NULL, NULL, NULL,
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[88], NULL,
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61], NULL,
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[19],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[8],
	&sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34],
	&sgatUnitSndObjects[38],
	&sgatUnitSndObjects[38],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[29],
	&sgatUnitSndObjects[64],
	&sgatUnitSndObjects[64],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[86],
	&sgatUnitSndObjects[86],
	&sgatUnitSndObjects[86],
	&sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[89],
	&sgatUnitSndObjects[94],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[62],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21], NULL, NULL, NULL, NULL,
	&sgatUnitSndObjects[56],
	&sgatUnitSndObjects[33],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[61],
	&sgatUnitSndObjects[12],
	&sgatUnitSndObjects[12],
	&sgatUnitSndObjects[12], NULL, NULL, NULL, NULL, NULL, NULL,
	&sgatUnitSndObjects[23],
	&sgatUnitSndObjects[23],
	&sgatUnitSndObjects[23],
	&sgatUnitSndObjects[87],
	&sgatUnitSndObjects[50],
	&sgatUnitSndObjects[50],
	&sgatUnitSndObjects[60], NULL,
	&sgatUnitSndObjects[39],
	&sgatUnitSndObjects[26],
	&sgatUnitSndObjects[40],
	&sgatUnitSndObjects[19],
	&sgatUnitSndObjects[71],
	&sgatUnitSndObjects[54], NULL,
	&sgatUnitSndObjects[82],
	&sgatUnitSndObjects[88],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[70],
	&sgatUnitSndObjects[69], NULL,
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[51],
	&sgatUnitSndObjects[89], NULL, NULL,
	&sgatUnitSndObjects[82],
	&sgatUnitSndObjects[82], NULL,
	&sgatUnitSndObjects[82],
	&sgatUnitSndObjects[82], NULL,
	&sgatUnitSndObjects[71],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[28],
	&sgatUnitSndObjects[28],
	&sgatUnitSndObjects[28],
	&sgatUnitSndObjects[28],
	&sgatUnitSndObjects[28],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[42],
	&sgatUnitSndObjects[12], NULL,
	&sgatUnitSndObjects[92],
	&sgatUnitSndObjects[12],
	&sgatUnitSndObjects[57],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[21],
	&sgatUnitSndObjects[12],
	&sgatUnitSndObjects[88],
};
static UNITSNDMONSTER *sgaptUnitSndMonsters[410] =
{
	&sgatUnitSndMonsters[55],
	&sgatUnitSndMonsters[55],
	&sgatUnitSndMonsters[55],
	&sgatUnitSndMonsters[55],
	&sgatUnitSndMonsters[55],
	&sgatUnitSndMonsters[83],
	&sgatUnitSndMonsters[83],
	&sgatUnitSndMonsters[83],
	&sgatUnitSndMonsters[83],
	&sgatUnitSndMonsters[83],
	&sgatUnitSndMonsters[4],
	&sgatUnitSndMonsters[4],
	&sgatUnitSndMonsters[4],
	&sgatUnitSndMonsters[4],
	&sgatUnitSndMonsters[4],
	&sgatUnitSndMonsters[25],
	&sgatUnitSndMonsters[25],
	&sgatUnitSndMonsters[25],
	&sgatUnitSndMonsters[25],
	&sgatUnitSndMonsters[18],
	&sgatUnitSndMonsters[18],
	&sgatUnitSndMonsters[18],
	&sgatUnitSndMonsters[18],
	&sgatUnitSndMonsters[18],
	&sgatUnitSndMonsters[79],
	&sgatUnitSndMonsters[79],
	&sgatUnitSndMonsters[79],
	&sgatUnitSndMonsters[79],
	&sgatUnitSndMonsters[79],
	&sgatUnitSndMonsters[52],
	&sgatUnitSndMonsters[52],
	&sgatUnitSndMonsters[52],
	&sgatUnitSndMonsters[52],
	&sgatUnitSndMonsters[52],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[78],
	&sgatUnitSndMonsters[78],
	&sgatUnitSndMonsters[78],
	&sgatUnitSndMonsters[78],
	&sgatUnitSndMonsters[78],
	&sgatUnitSndMonsters[9],
	&sgatUnitSndMonsters[9],
	&sgatUnitSndMonsters[9],
	&sgatUnitSndMonsters[9],
	&sgatUnitSndMonsters[9],
	&sgatUnitSndMonsters[1],
	&sgatUnitSndMonsters[1],
	&sgatUnitSndMonsters[1],
	&sgatUnitSndMonsters[1],
	&sgatUnitSndMonsters[1],
	&sgatUnitSndMonsters[23],
	&sgatUnitSndMonsters[23],
	&sgatUnitSndMonsters[23],
	&sgatUnitSndMonsters[23],
	&sgatUnitSndMonsters[23],
	&sgatUnitSndMonsters[19],
	&sgatUnitSndMonsters[19],
	&sgatUnitSndMonsters[19],
	&sgatUnitSndMonsters[19],
	&sgatUnitSndMonsters[19],
	&sgatUnitSndMonsters[61],
	&sgatUnitSndMonsters[61],
	&sgatUnitSndMonsters[61],
	&sgatUnitSndMonsters[61],
	&sgatUnitSndMonsters[61],
	&sgatUnitSndMonsters[48],
	&sgatUnitSndMonsters[48],
	&sgatUnitSndMonsters[48],
	&sgatUnitSndMonsters[48],
	&sgatUnitSndMonsters[48],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[30],
	&sgatUnitSndMonsters[30],
	&sgatUnitSndMonsters[30],
	&sgatUnitSndMonsters[30],
	&sgatUnitSndMonsters[30],
	&sgatUnitSndMonsters[40],
	&sgatUnitSndMonsters[40],
	&sgatUnitSndMonsters[40],
	&sgatUnitSndMonsters[40],
	&sgatUnitSndMonsters[64],
	&sgatUnitSndMonsters[64],
	&sgatUnitSndMonsters[64],
	&sgatUnitSndMonsters[64],
	&sgatUnitSndMonsters[3],
	&sgatUnitSndMonsters[3],
	&sgatUnitSndMonsters[3],
	&sgatUnitSndMonsters[3],
	&sgatUnitSndMonsters[3],
	&sgatUnitSndMonsters[36],
	&sgatUnitSndMonsters[36],
	&sgatUnitSndMonsters[36],
	&sgatUnitSndMonsters[36],
	&sgatUnitSndMonsters[36],
	&sgatUnitSndMonsters[24],
	&sgatUnitSndMonsters[24],
	&sgatUnitSndMonsters[24],
	&sgatUnitSndMonsters[24], NULL, NULL, NULL, NULL, NULL,
	&sgatUnitSndMonsters[76],
	&sgatUnitSndMonsters[76],
	&sgatUnitSndMonsters[76],
	&sgatUnitSndMonsters[76],
	&sgatUnitSndMonsters[35],
	&sgatUnitSndMonsters[35],
	&sgatUnitSndMonsters[35],
	&sgatUnitSndMonsters[35],
	&sgatUnitSndMonsters[77],
	&sgatUnitSndMonsters[77],
	&sgatUnitSndMonsters[77],
	&sgatUnitSndMonsters[77],
	&sgatUnitSndMonsters[17],
	&sgatUnitSndMonsters[17],
	&sgatUnitSndMonsters[17],
	&sgatUnitSndMonsters[17],
	&sgatUnitSndMonsters[17],
	&sgatUnitSndMonsters[67],
	&sgatUnitSndMonsters[67],
	&sgatUnitSndMonsters[67],
	&sgatUnitSndMonsters[67],
	&sgatUnitSndMonsters[73],
	&sgatUnitSndMonsters[73],
	&sgatUnitSndMonsters[73],
	&sgatUnitSndMonsters[73],
	&sgatUnitSndMonsters[73],
	&sgatUnitSndMonsters[2],
	&sgatUnitSndMonsters[2],
	&sgatUnitSndMonsters[2],
	&sgatUnitSndMonsters[2],
	&sgatUnitSndMonsters[2],
	&sgatUnitSndMonsters[43],
	&sgatUnitSndMonsters[43],
	&sgatUnitSndMonsters[43],
	&sgatUnitSndMonsters[43],
	&sgatUnitSndMonsters[43],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[98],
	&sgatUnitSndMonsters[87],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[90],
	&sgatUnitSndMonsters[101], NULL,
	&sgatUnitSndMonsters[92],
	&sgatUnitSndMonsters[99], &sgatUnitSndMonsters[0],
	NULL, NULL, &sgatUnitSndMonsters[85],
	&sgatUnitSndMonsters[11],
	&sgatUnitSndMonsters[11],
	&sgatUnitSndMonsters[11],
	&sgatUnitSndMonsters[11],
	&sgatUnitSndMonsters[11],
	&sgatUnitSndMonsters[10],
	&sgatUnitSndMonsters[10],
	&sgatUnitSndMonsters[10],
	&sgatUnitSndMonsters[10],
	&sgatUnitSndMonsters[10],
	&sgatUnitSndMonsters[56],
	&sgatUnitSndMonsters[56],
	&sgatUnitSndMonsters[56],
	&sgatUnitSndMonsters[56],
	&sgatUnitSndMonsters[56],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[94],
	&sgatUnitSndMonsters[95],
	&sgatUnitSndMonsters[88],
	&sgatUnitSndMonsters[49],
	&sgatUnitSndMonsters[49],
	&sgatUnitSndMonsters[49],
	&sgatUnitSndMonsters[49],
	&sgatUnitSndMonsters[49], NULL,
	&sgatUnitSndMonsters[42],
	&sgatUnitSndMonsters[42],
	&sgatUnitSndMonsters[42],
	&sgatUnitSndMonsters[42],
	&sgatUnitSndMonsters[50],
	&sgatUnitSndMonsters[50],
	&sgatUnitSndMonsters[50],
	&sgatUnitSndMonsters[50],
	&sgatUnitSndMonsters[50],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[98],
	&sgatUnitSndMonsters[98],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[26],
	&sgatUnitSndMonsters[26],
	&sgatUnitSndMonsters[26],
	&sgatUnitSndMonsters[26],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[16],
	&sgatUnitSndMonsters[6],
	&sgatUnitSndMonsters[6],
	&sgatUnitSndMonsters[6],
	&sgatUnitSndMonsters[6],
	&sgatUnitSndMonsters[6], NULL, NULL, NULL, NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, &sgatUnitSndMonsters[86],
	&sgatUnitSndMonsters[37],
	&sgatUnitSndMonsters[46], NULL, NULL, NULL, NULL,
	&sgatUnitSndMonsters[53],
	&sgatUnitSndMonsters[82],
	&sgatUnitSndMonsters[82],
	&sgatUnitSndMonsters[82],
	&sgatUnitSndMonsters[81],
	&sgatUnitSndMonsters[81],
	&sgatUnitSndMonsters[81],
	&sgatUnitSndMonsters[81],
	&sgatUnitSndMonsters[33],
	&sgatUnitSndMonsters[13],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[21],
	&sgatUnitSndMonsters[21],
	&sgatUnitSndMonsters[21],
	&sgatUnitSndMonsters[63],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[28],
	&sgatUnitSndMonsters[96],
	&sgatUnitSndMonsters[65],
	&sgatUnitSndMonsters[65],
	&sgatUnitSndMonsters[65],
	&sgatUnitSndMonsters[66],
	&sgatUnitSndMonsters[66],
	&sgatUnitSndMonsters[66],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[101],
	&sgatUnitSndMonsters[5], NULL,
	&sgatUnitSndMonsters[86],
	&sgatUnitSndMonsters[101],
	&sgatUnitSndMonsters[101],
	&sgatUnitSndMonsters[101],
	&sgatUnitSndMonsters[22],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[45],
	&sgatUnitSndMonsters[45],
	&sgatUnitSndMonsters[45],
	&sgatUnitSndMonsters[45],
	&sgatUnitSndMonsters[45],
	&sgatUnitSndMonsters[89],
	&sgatUnitSndMonsters[51],
	&sgatUnitSndMonsters[51],
	&sgatUnitSndMonsters[51],
	&sgatUnitSndMonsters[51],
	&sgatUnitSndMonsters[51],
	&sgatUnitSndMonsters[104],
	&sgatUnitSndMonsters[103],
	&sgatUnitSndMonsters[106],
	&sgatUnitSndMonsters[105], NULL,
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[1],
	&sgatUnitSndMonsters[98],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[75],
	&sgatUnitSndMonsters[75],
	&sgatUnitSndMonsters[75],
	&sgatUnitSndMonsters[74],
	&sgatUnitSndMonsters[74],
	&sgatUnitSndMonsters[74],
	&sgatUnitSndMonsters[20],
	&sgatUnitSndMonsters[20],
	&sgatUnitSndMonsters[20],
	&sgatUnitSndMonsters[47],
	&sgatUnitSndMonsters[47],
	&sgatUnitSndMonsters[47],
	&sgatUnitSndMonsters[71],
	&sgatUnitSndMonsters[71],
	&sgatUnitSndMonsters[71], NULL, NULL, NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndMonsters[59], NULL, NULL, NULL, NULL,
	NULL, &sgatUnitSndMonsters[56],
	&sgatUnitSndMonsters[56], NULL, NULL,
	&sgatUnitSndMonsters[107], NULL, NULL, NULL, NULL, NULL, NULL,
	&sgatUnitSndMonsters[102],
	&sgatUnitSndMonsters[91],
	&sgatUnitSndMonsters[14],
	&sgatUnitSndMonsters[14],
	&sgatUnitSndMonsters[14],
	&sgatUnitSndMonsters[14],
	&sgatUnitSndMonsters[7],
	&sgatUnitSndMonsters[80],
	&sgatUnitSndMonsters[80],
	&sgatUnitSndMonsters[80],
	&sgatUnitSndMonsters[70],
	&sgatUnitSndMonsters[70],
	&sgatUnitSndMonsters[70],
	&sgatUnitSndMonsters[27],
	&sgatUnitSndMonsters[27],
	&sgatUnitSndMonsters[27],
	&sgatUnitSndMonsters[55],
	&sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[15],
	&sgatUnitSndMonsters[72],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[107],
	&sgatUnitSndMonsters[32],
	&sgatUnitSndMonsters[32],
	&sgatUnitSndMonsters[32],
	&sgatUnitSndMonsters[38],
	&sgatUnitSndMonsters[39],
	&sgatUnitSndMonsters[83],
	&sgatUnitSndMonsters[8],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[93], NULL, NULL,
	&sgatUnitSndMonsters[31],
	&sgatUnitSndMonsters[70],
	&sgatUnitSndMonsters[41],
	&sgatUnitSndMonsters[41],
	&sgatUnitSndMonsters[41],
	&sgatUnitSndMonsters[41],
	&sgatUnitSndMonsters[107],
	&sgatUnitSndMonsters[107],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[34],
	&sgatUnitSndMonsters[62],
	&sgatUnitSndMonsters[62],
	&sgatUnitSndMonsters[41],
	&sgatUnitSndMonsters[41],
	&sgatUnitSndMonsters[44],
	&sgatUnitSndMonsters[44],
	&sgatUnitSndMonsters[44],
	&sgatUnitSndMonsters[44],
	&sgatUnitSndMonsters[44], NULL,
	&sgatUnitSndMonsters[58],
	&sgatUnitSndMonsters[68],
	&sgatUnitSndMonsters[69],
	&sgatUnitSndMonsters[97],
	&sgatUnitSndMonsters[29],
	&sgatUnitSndMonsters[43],
	&sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[60],
};
static UNITSNDPLAYER sgtUnitSndAmazon = { 2263, 2268, 2320, 2324, 2322, 2303, 2305, 2326, 2306, 2328, 2169 };
static UNITSNDPLAYER sgtUnitSndBarbarian = { 2287, 2292, 2387, 2391, 2389, 2370, 2372, 2393, 2373, 2395, 2209 };
static UNITSNDPLAYER sgtUnitSndNecromancer = { 2279, 2284, 2454, 2458, 2456, 2437, 2439, 2460, 2440, 2462, 2129 };
static UNITSNDPLAYER sgtUnitSndPaladin = { 2271, 2276, 2521, 2525, 2523, 2504, 2506, 2527, 2507, 2529, 2169 };
static UNITSNDPLAYER sgtUnitSndSorceress = { 2295, 2300, 2588, 2592, 2590, 2571, 2573, 2594, 2574, 2596, 2129 };
static UNITSNDPLAYER *sgaptUnitSndPlayers[5] =
{
	&sgtUnitSndAmazon,
	&sgtUnitSndSorceress,
	&sgtUnitSndNecromancer,
	&sgtUnitSndPaladin,
	&sgtUnitSndBarbarian,
};
static UNITSNDLEVELSONG sgatUnitSndLevelSongs[10] =
{
	{ 17, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 36 },
	{ 34, 35, 36, 37, 0, 0, 0, 0, 0, 0, 6, 38 },
	{ 8, 9, 10, 11, 12, 13, 14, 15, 16, 0, 1, 39 },
	{ 29, 30, 31, 0, 0, 0, 0, 0, 0, 0, 6, 40 },
	{ 26, 27, 0, 0, 0, 0, 0, 0, 0, 0, 3, 41 },
	{ 20, 21, 22, 23, 24, 25, 0, 0, 0, 0, 5, 42 },
	{ 38, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 44 },
	{ 2, 3, 4, 5, 6, 7, 0, 0, 0, 0, 1, 45 },
	{ 74, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 53 },
	{ 58, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 54 },
};
static UNITSNDLEVELSONG *sgaptUnitSndLevelSongs[11] =
{
	&sgatUnitSndLevelSongs[0],
	&sgatUnitSndLevelSongs[1],
	&sgatUnitSndLevelSongs[2],
	&sgatUnitSndLevelSongs[3],
	&sgatUnitSndLevelSongs[4],
	&sgatUnitSndLevelSongs[5],
	&sgatUnitSndLevelSongs[6],
	&sgatUnitSndLevelSongs[7],
	&sgatUnitSndLevelSongs[8],
	&sgatUnitSndLevelSongs[9],
};
int sganLevelSongPlayed[109] = {0};
DWORD sgdwUnitSnd10145bec = 0;
DWORD sgdwUnitSnd10145bf0 = 0;
DWORD sgdwUnitSnd10145bf4 = 0;
DWORD sgdwUnitSnd10145bf8 = 0;
DWORD sgdwUnitSnd10145bfc = 0;
DWORD sgdwUnitSnd10145c00 = 0;

void __fastcall UnitSndGetHitSounds(UNIT *ptUnit, DWORD dwHitClass, BOOL fHit, DWORD *pdwSound, DWORD *pdwSound2);
int __fastcall UnitSndGetFloorKind(UNIT *ptUnit);
static void __fastcall UnitSndSetAmbientTick(UNIT *ptUnit, DWORD dwTick);

#define NUM_LEVEL_IDS			109

static __inline void UnitSndSetLastSoundTick(UNIT *ptUnit, DWORD dwTick);
static UNITSNDMONSTER *__fastcall UnitSndGetMonsterRecord(UNIT *ptUnit);
static UNITSNDNODE **__fastcall UnitSndList(UNIT *ptUnit);
static DWORD __fastcall UnitSndGetLastSoundTick(UNIT *ptUnit);
static DWORD __fastcall UnitSndGetAmbientTick(UNIT *ptUnit);
static void __fastcall UnitSndRemoveMonsterSounds(UNIT *ptUnit);
static void __fastcall UnitSndPlayDeathHitSounds(UNIT *ptUnit, DWORD dwMode);
static void __fastcall UnitSndPlaySkillSounds(UNIT *ptUnit, DWORD dwMode);

static const UNITSTATEOVERLAY sgatUnitStateOverlays[NUM_UNITSTATEOVERLAYS] =
{
	{ 32, 81 },
	{ 48, 36 },
	{ 64, 1 },
	{ 16, 54 },
	{ 112, 147 },
	{ 128, 21 },
	{ 144, 113 },
};
extern const int gnUnitSndUnused = 7;
void __fastcall UnitSndSetKeptCommand(DWORD dwCmd, UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	ptUnit->nKeptCmd = dwCmd;
	ptUnit->dwKeptCmdPending = 0;
	ptUnit->dwKeptTargetType = eTOU;
	ptUnit->dwKeptTargetId = dwId;
}

DWORD __fastcall UnitSndGetKeptCommand(UNIT *ptUnit)
{
	return ptUnit->nKeptCmd;
}

void __fastcall UnitSndClearKeptCommand(UNIT *ptUnit)
{
	ptUnit->dwKeptCmdPending = 0;
	ptUnit->nKeptCmd = 0;
	ptUnit->dwKeptTargetType = 0;
	ptUnit->dwKeptTargetId = 0;
}

void __fastcall UnitSndAddHitOverlay(UNIT *ptUnit, DWORD dwMode)
{
	int nIdx;
	DWORD dwState;
	int nOverlay;
	const UNITSTATEOVERLAY *ptRow;

	if (ptUnit->eType == UNIT_PLAYER)
	{
		if (dwMode != 0 && dwMode != 4 && dwMode != 19)
			return;
	}
	else if (ptUnit->eType == UNIT_MONSTER)
	{
		if (dwMode != 0 && dwMode != 3 && dwMode != 13)
			return;
	}
	else
		return;
	dwState = ptUnit->dwHitClass & 240;
	if (!dwState || !(ptUnit->dwHitClass & 15))
		return;
	nOverlay = -1;
	for (nIdx = 0; nIdx < NUM_UNITSTATEOVERLAYS; nIdx++)
	{
		if (sgatUnitStateOverlays[nIdx].dwState == dwState)
			nOverlay = sgatUnitStateOverlays[nIdx].nOverlay;
	}
	if (nOverlay == -1)
		return;
	GfxUnitAddOverlay(ptUnit, (DWORD)nOverlay, 2, 0, 0, 0, 0, 0);
}

void __fastcall UnitSndChangeMode(UNIT *ptUnit, DWORD dwMode)
{
	FriendlyNothing();
	ptUnit->dwFlags0 &= ~64;
	if (UnitSetMode(ptUnit, dwMode))
	{
		GfxUnitLoadSet(ptUnit, 0);
		UnitSndAddHitOverlay(ptUnit, dwMode);
		UnitSndPlayModeSounds(ptUnit, dwMode, FALSE);
	}
}

void __fastcall UnitSndChangeModeQuiet(UNIT *ptUnit, DWORD dwMode)
{
	FriendlyNothing();
	ptUnit->dwFlags0 &= ~64;
	if (UnitSetMode(ptUnit, dwMode))
		GfxUnitLoadSet(ptUnit, 0);
}

void __fastcall UnitSndInit(void)
{
	int i;

	sgdwUnitSnd10145bec = 0;
	sgdwUnitSnd10145bf0 = 0;
	sgdwUnitSnd10145bf4 = 90;
	sgdwUnitSnd10145bf8 = 0;
	sgdwUnitSnd10145bfc = 0;
	for (i = 0; i < NUM_LEVEL_IDS; i++)
		sganLevelSongPlayed[i] = 0;
}

static __inline UNITSNDPLAYER *UnitSndPlayer(DWORD eUnitClass)
{
#line 4152
	D2ASSERT(eUnitClass < NUM_PLAYERCLASS);
	return sgaptUnitSndPlayers[eUnitClass];
}

DWORD __fastcall UnitSndGetHitClassSound(UNIT *ptUnit, DWORD dwHitClass)
{
	int eHitClassBase;

#line 4183
	D2ASSERT(ptUnit);
	eHitClassBase = (int)(dwHitClass & 15);
#line 4187
	D2ASSERT(eHitClassBase >= EHITCLASS_NONE && eHitClassBase < NUM_EHITCLASSES);
	return sgatHitClassSounds[eHitClassBase].dwSound;
}

DWORD __fastcall UnitSndCalcHitClassLength(UNIT *ptUnit, DWORD dwHitClass)
{
	int eHitClassBase;
	DWORD dwRate;

#line 4198
	D2ASSERT(ptUnit);
	eHitClassBase = (int)(dwHitClass & 15);
#line 4202
	D2ASSERT(eHitClassBase >= EHITCLASS_NONE && eHitClassBase < NUM_EHITCLASSES);
	dwRate = ptUnit->nAnimRate;
	if (!dwRate)
		dwRate = 1;
	return (((DWORD)sgatHitClassSounds[eHitClassBase].nFrames << 8) + 128) / dwRate;
}

void __fastcall UnitSndGetHitSounds(UNIT *ptUnit, DWORD dwHitClass, BOOL fHit, DWORD *pdwSound, DWORD *pdwSound2)
{
	DWORD eType;
	DWORD dwHigh;

#line 4221
	D2ASSERT(ptUnit);
	{
		eType = GfxUtil100d25b0(ptUnit);
		*pdwSound = 0;
		*pdwSound2 = 0;
		if (eType == UNIT_MONSTER && ((MONSTATS *)MonsterTblsGetStats(GFXUTILUnitGetClass(ptUnit)))->bIsCritter)
			return;
		dwHigh = dwHitClass & 240;
		switch (dwHitClass & 15)
		{
		case 1:
			*pdwSound = 308;
			break;
		case 8:
		case 9:
			*pdwSound = 316;
			break;
		case 6:
		case 7:
			*pdwSound = 322;
			break;
		case 2:
		case 3:
		case 4:
		case 5:
			*pdwSound = 328;
			break;
		case 10:
		case 11:
			*pdwSound = 334;
			break;
		case 12:
			*pdwSound = 312;
			break;
		}
		switch (dwHigh)
		{
		case 32:
			*pdwSound2 = *pdwSound ? 343 : 340;
			break;
		case 48:
			if (!*pdwSound)
			{
				*pdwSound2 = 346;
				break;
			}
			if (eType == UNIT_PLAYER)
			{
				if (!fHit)
					break;
			}
			else if (eType == UNIT_MONSTER && !fHit)
				break;
			*pdwSound2 = 349;
			break;
		case 64:
			*pdwSound2 = *pdwSound ? 359 : 355;
			break;
		case 80:
			if (!*pdwSound)
			{
				*pdwSound2 = 363;
				break;
			}
			if (eType == UNIT_PLAYER)
			{
				if (!fHit)
					break;
			}
			else if (eType == UNIT_MONSTER && !fHit)
				break;
			*pdwSound2 = 363;
			break;
		case 16:
			if (*pdwSound)
				*pdwSound2 = 366;
			break;
		case 96:
			*pdwSound2 = 369;
			break;
		case 112:
			*pdwSound2 = 382;
			break;
		case 128:
			*pdwSound2 = 1813;
			break;
		case 176:
			*pdwSound2 = 378;
			break;
		}
	}
}

DWORD __fastcall UnitSndGetHitClassGroup(UNIT *ptUnit, DWORD dwHitClass)
{
	DWORD dwSound;

#line 4353
	D2ASSERT(ptUnit);
	dwSound = 0;
	switch (dwHitClass & 15)
	{
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
		dwSound = 385;
		break;
	case 10:
	case 11:
		dwSound = 388;
		break;
	}
	return dwSound;
}

void __fastcall UnitSndAddInstance(UNIT *ptUnit, DWORD hInst)
{
	(void)D2SoundUtilListPush(UnitSndList(ptUnit), hInst);
}

void __fastcall UnitSndRemoveInstance(UNIT *ptUnit, DWORD hInst)
{
	D2SoundUtilListRemove(UnitSndList(ptUnit), hInst);
}

DWORD __fastcall UnitSndFindInstanceInGroup(UNIT *ptUnit, DWORD dwSound)
{
	int nFirst;
	int nCount;
	UNITSNDNODE *ptNode;
	int nSound;
	DWORD hInst;

#line 4416
	D2ASSERT(ptUnit);
	if (!SoundChanIsActive())
		return 0;
	nFirst = SoundHdrGetGroupFirst((int)dwSound);
	nCount = SoundHdrGetGroupSize(nFirst);
	for (ptNode = (UNITSNDNODE *)ptUnit->field_98; ptNode; ptNode = ptNode->ptNext)
	{
		hInst = ptNode->hInst;
		nSound = SoundInstGetSound(hInst);
		if (nSound >= nFirst && nSound < nFirst + nCount)
			return hInst;
	}
	return 0;
}

DWORD __fastcall UnitSndGetFirstInstance(UNIT *ptUnit)
{
	UNITSNDNODE *ptNode;

#line 4444
	D2ASSERT(ptUnit);
	ptNode = (UNITSNDNODE *)ptUnit->field_98;
	if (ptNode)
		return ptNode->hInst;
	return 0;
}

void __fastcall UnitSndRemoveInstances(UNIT *ptUnit, DWORD dwForce)
{
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;

	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
		SoundInstRemoveUnitMaybeStop(ptNode->hInst, ptUnit, dwForce);
		ptNode = ptNext;
	}
}

void __fastcall UnitSndRemoveLoopInstances(UNIT *ptUnit)
{
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;

	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		hInst = ptNode->hInst;
		ptNext = ptNode->ptNext;
		if (SoundHdrGetLoop(SoundInstGetSound(hInst)))
			SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 0);
		ptNode = ptNext;
	}
}

static __inline DRLGTILE *UnitSndFindRoomTile(DWORD hRoom, int nX, int nY, int *pnTileX, int *pnCount)
{
	GAMERECT atRect[2];
	int nTileY;
	DRLGTILE *ptTiles;
	DRLGTILE *ptTile;
	DWORD i;

	D2CommonDungeonRoomCopyRects(hRoom, atRect);
	*pnTileX = (nX - atRect[0].nX) / 5;
	nTileY = (nY - atRect[0].nY) / 5;
	ptTiles = (DRLGTILE *)D2CommonDungeonRoomGetSecondTileArray(hRoom, pnCount);
	for (i = 0; i < (DWORD)*pnCount; i++)
	{
		ptTile = &ptTiles[i];
		if (ptTile->nX == *pnTileX && ptTile->nY == nTileY)
			return ptTile;
	}
	return NULL;
}

static __inline int UnitSndGetTileKind(DRLGTILE *ptTile)
{
	WORD wFlags;

	if (!ptTile->pTile)
		return 0;
	wFlags = ((D2TILE *)ptTile->pTile)->wFlags;
	if (wFlags & 32)
		return 1;
	if (wFlags & 8)
		return 2;
	if (wFlags & 16)
		return 3;
	if (wFlags & 64)
		return 4;
	if (wFlags & 128)
		return 5;
	return 0;
}

int __fastcall UnitSndGetFloorKind(UNIT *ptUnit)
{
	SOUNDENVIRON *ptEnviron;
	int nKind;
	int nX;
	int nY;
	DWORD hRoom;
	DRLGTILE *ptTile;
	int nTileKind;
	int nNear;
	int k;

	ptEnviron = SoundHdrGetEnviron(SoundHdrGetPlayerSoundEnv());
	nKind = 1;
	if (ptEnviron && ptEnviron->nMaterial1 > 0 && ptEnviron->nMaterial1 < 6)
		nKind = ptEnviron->nMaterial1;
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	hRoom = UnitGetPathRoom(ptUnit);
	ptTile = UnitSndFindRoomTile(hRoom, nX, nY, &k, &nNear);
	if (ptTile)
	{
		nTileKind = UnitSndGetTileKind(ptTile);
		if (nTileKind)
			return nTileKind;
		return nKind;
	}
	{
		DWORD *phNear;
		D2CommonDungeonRoomGetNear(hRoom, &phNear, &nNear);
		for (k = 0; k < nNear; k++)
		{
			int nTileX;
			int nCount;
			ptTile = UnitSndFindRoomTile(phNear[k], nX, nY, &nTileX, &nCount);
			if (ptTile)
			{
				nTileKind = UnitSndGetTileKind(ptTile);
				if (nTileKind)
					return nTileKind;
				break;
			}
		}
	}
	return nKind;
}

DWORD __fastcall UnitSndGetFootstepSound(UNIT *ptUnit, BOOL fRun)
{
	UNITSNDMONSTER *ptRecord = NULL;
	DWORD dwSound = 0;
	DWORD eType;

	eType = GfxUtil100d25b0(ptUnit);
	if (eType == UNIT_PLAYER)
		dwSound = UnitSndPlayer(GFXUTILUnitGetClass(ptUnit))->dwFootstepSound;
	else if (eType == UNIT_MONSTER)
	{
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return 0;
		dwSound = ptRecord->dwFootstepSound;
	}
	else
		dwSound = 0;
	if (!dwSound)
		return 0;
	switch (UnitSndGetFloorKind(ptUnit))
	{
	case 2:
		dwSound += 4;
		break;
	case 3:
		dwSound += 8;
		break;
	case 4:
		dwSound += 12;
		break;
	case 5:
		dwSound += 16;
		break;
	}
	if (fRun)
		dwSound += 20;
	return dwSound;
}

static __inline DWORD UnitSndLastStep(UNIT *ptUnit)
{
#line 4576
	D2ASSERT(ptUnit);
	return ptUnit->dwLastStepTick;
}

void __fastcall UnitSndUpdateFootsteps(UNIT *ptUnit)
{
	DWORD eType;
	DWORD dwMode;
	BOOL fSteps;
	DWORD dwBase;
	int nFrame;
	DWORD dwRate;
	DWORD dwFrames;
	DWORD dwSteps;
	int nFirst;
	DWORD dwSound2;
	DWORD dwChance;
	UNITSNDMONSTER *ptRecord;
	DWORD dwTick;
	DWORD dwPeriod;
	DWORD dwSince;
	DWORD dwStep;
	int nAt;
	int nAfter;
	int nBefore;
	DWORD hInst;
	int nVolume;

	eType = GfxUtil100d25b0(ptUnit);
	dwMode = GFXUTILUnitGetMode(ptUnit);
	if (eType == UNIT_MONSTER)
	{
		dwBase = MonsterUnitGetTypeLocalIndex(ptUnit);
		fSteps = FALSE;
		if (dwMode == 2 || dwMode == 15)
			fSteps = TRUE;
		if (dwBase == 15 && dwMode == 1)
			fSteps = TRUE;
		else if (dwBase == 110)
			fSteps = dwMode == 8;
		if (!fSteps)
			return;
	}
	nFrame = ptUnit->nAnimPos;
	dwFrames = ptUnit->nAnimLength;
	dwRate = ptUnit->nAnimRate;
	if (!dwRate)
		return;
	nFirst = 0;
	dwSteps = 2;
	dwSound2 = 0;
	dwChance = 100;
	if (eType == UNIT_MONSTER)
	{
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (ptRecord)
		{
			nFirst = (int)(ptRecord->dwFirstStepFrame << 8);
			dwSteps = ptRecord->dwNumSteps;
			dwSound2 = ptRecord->dwFootstepSound2;
			dwChance = ptRecord->dwFootstep2Chance;
			if (!dwSteps)
				return;
		}
	}
	dwTick = GameGetFrameNumber();
	dwPeriod = dwFrames / (dwSteps * dwRate);
	dwSince = dwTick - UnitSndLastStep(ptUnit);
	if (dwSteps > 1 && dwSince < dwPeriod * 2 / 3)
		return;
	dwStep = dwFrames / dwSteps;
	nAt = ClientCalcCircularDistance(nFrame, nFirst, (int)dwStep);
	nAfter = ClientCalcCircularDistance(nFrame + (int)dwRate, nFirst, (int)dwStep);
	nBefore = ClientCalcCircularDistance(nFrame - (int)dwRate, nFirst, (int)dwStep);
	if (nAt >= nAfter || nAt >= nBefore)
		return;
	fSteps = FALSE;
	if (eType == UNIT_PLAYER && dwMode == 3)
		fSteps = TRUE;
	else if (eType == UNIT_MONSTER && dwMode == 15)
		fSteps = TRUE;
	hInst = SoundInstCreateOrReuse(UnitSndGetFootstepSound(ptUnit, fSteps), ptUnit, 0, 0, 0);
	if (hInst)
	{
		nVolume = 255;
		if (ptUnit != UnitGetPlayer())
			nVolume = 200;
		if (dwSince > dwPeriod * 3 / 2)
			nVolume = nVolume * 160 / 255;
		SoundInstSetVolume(hInst, (DWORD)nVolume);
	}
	if (dwSound2 && (DWORD)SoundSongRollBelow(100) < dwChance)
		SoundInstCreateOrReuse(dwSound2, ptUnit, 0, 0, 0);
	ptUnit->dwLastStepTick = dwTick;
}

void __fastcall UnitSndRemoveSkillSounds(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptRecord;
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;
	int nGroup;

	if (GfxUtil100d25b0(ptUnit) != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		hInst = ptNode->hInst;
		ptNext = ptNode->ptNext;
		nGroup = SoundHdrGetGroupFirst(SoundInstGetSound(hInst));
		if (nGroup == (int)ptRecord->dwSkill1Sound || nGroup == (int)ptRecord->dwSkill2Sound || nGroup == (int)ptRecord->dwSkill3Sound || nGroup == (int)ptRecord->dwSkill4Sound)
			SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 1);
		ptNode = ptNext;
	}
}

static __inline BYTE UnitSndModeTaken(UNIT *ptUnit)
{
#line 4488
	D2ASSERT(ptUnit);
	return ptUnit->field_90;
}

static __inline UNITSNDOBJECT *UnitSndObject(UNIT *ptUnit, int nMode)
{
	DWORD eUnitClass;

	eUnitClass = GFXUTILUnitGetClass(ptUnit);
#line 4962
	D2ASSERT(eUnitClass < NUM_OBJECTS && nMode < NUM_OBJECTMODES);
	return sgaptUnitSndObjects[eUnitClass];
}

void UnitSndPlayObjectSound(UNIT *ptUnit, DWORD dwSound)
{
	DWORD hInst;
	DWORD hNode;
	int nFirst;
	int nCount;
	int nSound;
	UNITSNDNODE *ptNode;

	hInst = 0;
	if (SoundChanIsActive())
	{
		nFirst = SoundHdrGetGroupFirst((int)dwSound);
		nCount = SoundHdrGetGroupSize(nFirst);
		for (ptNode = *UnitSndList(ptUnit); ptNode; ptNode = ptNode->ptNext)
		{
			hNode = ptNode->hInst;
			nSound = SoundInstGetSound(hNode);
			if (nSound >= nFirst && nSound < nFirst + nCount)
			{
				hInst = hNode;
				break;
			}
		}
	}
	if (!hInst)
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
}

BOOL UnitSndModeUnchanged(UNIT *ptUnit, int nMode)
{
	if (UnitSndModeTaken(ptUnit) && nMode == (int)ptUnit->field_94)
		return TRUE;
	return FALSE;
}

static DWORD UnitSndGetObjectSound(UNIT *ptUnit, int nMode)
{
	DWORD eUnitClass;
	UNITSNDOBJECT *ptObject;
	DWORD dwSound;

	eUnitClass = GFXUTILUnitGetClass(ptUnit);
#line 4982
	D2ASSERT(eUnitClass < NUM_OBJECTS && nMode < NUM_OBJECTMODES);
	ptObject = sgaptUnitSndObjects[eUnitClass];
	dwSound = 0;
	if (ptObject)
	{
		if (eUnitClass == 61)
			dwSound = sgatUnitSndObjects[16].adwSound[nMode];
		else if (ptObject->dwSound1 || ptObject->dwSound2)
		{
			if (ptObject->nSound1Mode == nMode || ptObject->nSound1Mode == 8)
				dwSound = ptObject->dwSound1;
			else if (ptObject->nSound2Mode == nMode || ptObject->nSound2Mode == 8)
				dwSound = ptObject->dwSound2;
		}
	}
	return dwSound;
}

static void UnitSndPlayGibbetSound(UNIT *ptUnit, int nMode)
{
	if (GFXUTILUnitGetClass(ptUnit) == 26 && nMode == 0 && !UnitSndGetAmbientTick(ptUnit) && UnitGetProximityMetric(ptUnit, UnitGetPlayer()) < 20)
	{
		SoundInstCreateOrReuse(2829, ptUnit, 0, 0, 0);
		ptUnit->field_a0 = GameGetFrameNumber();
	}
}

static BOOL UnitSndIsIdleMode(UNIT *ptUnit, int nMode)
{
	DWORD dwBase;
	BOOL fSounds;
	BOOL fClassMode;

	dwBase = MonsterUnitGetTypeLocalIndex(ptUnit);
	fSounds = FALSE;
	if (nMode == 1 || nMode == 2 || nMode == 15)
		fSounds = TRUE;
	fClassMode = FALSE;
	if (dwBase == 110)
	{
		if (nMode == 8)
			fClassMode = TRUE;
	}
	else if (dwBase == 136 && nMode == 11)
		fClassMode = TRUE;
	if (fClassMode)
		fSounds = TRUE;
	return fSounds;
}

static __inline DWORD UnitSndGetAmbientSound(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptRecord;

	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return 0;
	return ptRecord->dwAmbientSound;
}

static __inline BOOL UnitSndIsInTown(UNIT *ptUnit)
{
	DWORD hRoom;

	hRoom = UnitGetPathRoom(ptUnit);
	return hRoom && DungeonRoomIsTown(hRoom);
}

void __fastcall UnitSndUpdateModeSounds(UNIT *ptUnit)
{
	int nMode;
	UNITSNDOBJECT *ptObject;
	DWORD dwSound;
	BOOL fAlways;
	UNITSNDMONSTER *ptRecord;
	DWORD dwTick;
	DWORD dwDelay;

	nMode = (int)GFXUTILUnitGetMode(ptUnit);
	if (GfxUtil100d25b0(ptUnit) == UNIT_OBJECT)
	{
		UnitSndPlayGibbetSound(ptUnit, nMode);
		if (UnitSndModeUnchanged(ptUnit, nMode))
			return;
		dwSound = UnitSndGetObjectSound(ptUnit, nMode);
		if (dwSound)
			UnitSndPlayObjectSound(ptUnit, dwSound);
		else
			UnitSndRemoveLoopInstances(ptUnit);
		fAlways = FALSE;
		if (GFXUTILUnitGetClass(ptUnit) == 59)
			fAlways = TRUE;
		if (ptUnit->field_90 || fAlways)
		{
			int nPrev = ptUnit->field_94;
			ptObject = UnitSndObject(ptUnit, nMode);
			if (ptObject && !(ptObject == &sgatUnitSndObjects[94] && nPrev > nMode))
			{
				dwSound = ptObject->adwSound[nMode];
				if (dwSound)
					SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
			}
		}
		ptUnit->field_90 = 1;
		ptUnit->field_94 = (DWORD)nMode;
	}
	else if (GfxUtil100d25b0(ptUnit) == UNIT_MONSTER)
	{
		if (!UnitSndIsIdleMode(ptUnit, nMode))
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return;
		dwSound = UnitSndGetAmbientSound(ptUnit);
		dwTick = GameGetFrameNumber();
		dwDelay = ptRecord->dwAmbientDelay;
		if (!dwSound || UnitSndFindInstanceInGroup(ptUnit, dwSound))
			return;
		if (dwTick - sgdwUnitSnd10145bec < sgdwUnitSnd10145bf4)
			return;
		if (dwTick - UnitSndGetLastSoundTick(ptUnit) < dwDelay)
			return;
		if (dwTick - UnitSndGetAmbientTick(ptUnit) < dwDelay)
			return;
		if (UnitSndIsInTown(ptUnit))
			return;
		if (!SoundInstTestUnitHeard(ptUnit))
			return;
		if (SoundSongRollBelow(15))
			return;
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
		sgdwUnitSnd10145bec = dwTick;
		UnitSndSetAmbientTick(ptUnit, dwTick);
		sgdwUnitSnd10145bf4 = SoundSongRollBetween(30, 90);
	}
}

static UNITSNDMONSTER *__fastcall UnitSndGetMonsterRecord(UNIT *ptUnit)
{
	DWORD eUnitClass;
	UNITSNDMONSTER *ptRecord;

	eUnitClass = GFXUTILUnitGetClass(ptUnit);
#line 4162
	D2ASSERT(eUnitClass < NUM_MONSTERCLASS);
	ptRecord = sgaptUnitSndMonsters[eUnitClass];
	if (ptRecord == &sgatUnitSndMonsters[83] && (MonsterIsUnique(ptUnit) || MonsterIsMinion(ptUnit)))
		return &sgatUnitSndMonsters[84];
	if (ptRecord == &sgatUnitSndMonsters[9] && MonsterIsSuperUnique(ptUnit) && !DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(ptUnit))))
		return &sgatUnitSndMonsters[12];
	return ptRecord;
}

static UNITSNDNODE **__fastcall UnitSndList(UNIT *ptUnit)
{
#line 4389
	D2ASSERT(ptUnit);
	return (UNITSNDNODE **)&ptUnit->field_98;
}

static DWORD __fastcall UnitSndGetLastSoundTick(UNIT *ptUnit)
{
#line 4532
	D2ASSERT(ptUnit);
	return ptUnit->field_9c;
}

static DWORD __fastcall UnitSndGetAmbientTick(UNIT *ptUnit)
{
#line 4554
	D2ASSERT(ptUnit);
	return ptUnit->field_a0;
}

static void __fastcall UnitSndSetAmbientTick(UNIT *ptUnit, DWORD dwTick)
{
#line 4565
	D2ASSERT(ptUnit);
	ptUnit->field_a0 = dwTick;
}

void __fastcall UnitSndPlayHitSounds(UNIT *ptUnit, DWORD dwMode, BOOL fDelay)
{
	DWORD dwHitClass;
	DWORD dwSound;
	DWORD dwDelay;
	UNITSNDMONSTER *ptRecord;
	UNITSNDMONSTER *ptOwn;
	DWORD dwChance;
	BOOL fPlay;
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;
	int nIdle;
	DWORD dwSound2;
	DWORD dwDelay2;
	DWORD dwVolume;
	DWORD dwRate;
	DWORD eType;

	eType = GfxUtil100d25b0(ptUnit);
	if (eType == UNIT_PLAYER)
	{
		dwHitClass = UnitGetStateByte(ptUnit);
		dwSound = UnitSndGetHitClassSound(ptUnit, dwHitClass);
		dwDelay = UnitSndCalcHitClassLength(ptUnit, dwHitClass);
		if (!fDelay)
			dwDelay = 0;
		SoundInstCreateOrReuse(dwSound, ptUnit, dwDelay, 0, 0);
		UnitSndSetLastSoundTick(ptUnit, GameGetFrameNumber());
		return;
	}
	if (eType != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	dwSound = dwMode == 4 ? ptRecord->dwAttack1Sound : ptRecord->dwAttack2Sound;
	dwDelay = dwMode == 4 ? ptRecord->dwAttack1Delay : ptRecord->dwAttack2Delay;
	if (!fDelay)
		dwDelay = 0;
	if (dwMode == 4)
		dwChance = ptRecord->dwAttack1Chance;
	else
		dwChance = ptRecord->dwAttack2Chance;
	fPlay = TRUE;
	if (!dwSound)
		fPlay = FALSE;
	if (dwChance < 100)
	{
		if (GameGetFrameNumber() - sgdwUnitSnd10145bf0 < 15)
			fPlay = FALSE;
		if (SoundInstTestUnitSpeechPlaying(ptUnit))
			fPlay = FALSE;
	}
	if (fPlay && (int)SoundSongRollBelow(100) < (int)dwChance)
	{
		ptNode = *UnitSndList(ptUnit);
		while (ptNode)
		{
			ptNext = ptNode->ptNext;
			hInst = ptNode->hInst;
			ptOwn = UnitSndGetMonsterRecord(ptUnit);
			nIdle = !ptOwn ? 0 : (int)ptOwn->dwAmbientSound;
			if (SoundHdrGetGroupFirst(SoundInstGetSound(hInst)) == nIdle)
			{
				if (!SoundInstHasMultipleUnits(hInst))
					SoundInstFadeToVolume(hInst, 0, 0, 6);
				else
					SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 1);
			}
			ptNode = ptNext;
		}
		SoundInstCreateOrReuse(dwSound, ptUnit, dwDelay, 0, 0);
		UnitSndSetLastSoundTick(ptUnit, GameGetFrameNumber());
		sgdwUnitSnd10145bf0 = GameGetFrameNumber();
	}
	dwRate = ptUnit->nAnimRate;
	if (!dwRate)
		dwRate = 1;
	if (dwMode == 4)
	{
		dwSound2 = ptRecord->dwAttack1Sound2;
		dwDelay2 = ptRecord->dwAttack1Delay2;
	}
	else
	{
		dwSound2 = ptRecord->dwAttack2Sound2;
		dwDelay2 = ptRecord->dwAttack2Delay2;
	}
	dwDelay2 = ((dwDelay2 << 8) + 128) / dwRate;
	if (dwMode == 4)
		dwVolume = ptRecord->dwAttack1Volume2;
	else
		dwVolume = ptRecord->dwAttack2Volume2;
	hInst = SoundInstCreateOrReuse(dwSound2, ptUnit, dwDelay2, 0, 0);
	if (hInst)
		SoundInstSetVolume(hInst, dwVolume);
}

void __fastcall UnitSndPlayModeSounds(UNIT *ptUnit, DWORD dwMode, BOOL fMode)
{
	DWORD eType;
	DWORD dwClass;
	UNITSNDMONSTER *ptRecord;
	DWORD hSkill;
	DWORD dwSkill;

	eType = GfxUtil100d25b0(ptUnit);
	dwClass = GFXUTILUnitGetClass(ptUnit);
	if (!fMode)
		dwMode = GFXUTILUnitGetMode(ptUnit);
	if (eType == UNIT_PLAYER)
	{
		switch (dwMode)
		{
		case 7:
		case 8:
			UnitSndPlayHitSounds(ptUnit, dwMode, TRUE);
			return;
		case 15:
			if (dwClass == 4)
				UnitSndPlayHitSounds(ptUnit, 15, TRUE);
			break;
		case 0:
		case 4:
		case 19:
			UnitSndPlayDeathHitSounds(ptUnit, dwMode);
			break;
		case 9:
			SoundInstCreateOrReuse(UnitSndGetHitClassGroup(ptUnit, ptUnit->dwHitClass), ptUnit, 0, 0, 0);
			ptUnit->field_9c = GameGetFrameNumber();
			sgdwUnitSnd10145bf0 = GameGetFrameNumber();
			break;
		case 12:
			SoundInstCreateOrReuse(242, ptUnit, 0, 0, 0);
			break;
		}
		return;
	}
	if (eType != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (hSkill)
#line 5423
		dwSkill = D2CommonSkillsGetNodeType(hSkill);
	else
		dwSkill = 221;
	if (dwMode == 14)
	{
		if (ptRecord == &sgatUnitSndMonsters[3])
			dwMode = 4;
		if (ptRecord == &sgatUnitSndMonsters[5] && dwSkill == 167)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[13] && dwSkill == 198)
			SoundInstCreateOrReuse(630, ptUnit, 0, 0, 0);
		if ((ptRecord == &sgatUnitSndMonsters[19] || ptRecord == &sgatUnitSndMonsters[45]) && dwSkill == 181)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[24] || ptRecord == &sgatUnitSndMonsters[46])
		{
			if (dwSkill == 157)
				dwMode = 8;
			else if (dwSkill == 182)
				dwMode = 9;
			else if (dwSkill == 181)
				dwMode = 10;
		}
		if (ptRecord == &sgatUnitSndMonsters[26] && dwSkill == 167)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[30])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[35])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[37])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[42])
			dwMode = 4;
		if (ptRecord == &sgatUnitSndMonsters[51] && dwSkill == 216)
			dwMode = 0;
		if (ptRecord == &sgatUnitSndMonsters[52])
			dwMode = 4;
		if (ptRecord == &sgatUnitSndMonsters[54])
			dwMode = 5;
		if (ptRecord == &sgatUnitSndMonsters[55] && dwSkill == 158)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[75])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[77])
			dwMode = 8;
	}
	if (dwMode == 7)
	{
		if (ptRecord == &sgatUnitSndMonsters[73])
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[77])
			dwMode = 9;
	}
	switch (dwMode)
	{
	case 4:
	case 5:
		UnitSndPlayHitSounds(ptUnit, dwMode, TRUE);
		return;
	case 0:
	case 3:
	case 13:
		UnitSndPlayDeathHitSounds(ptUnit, dwMode);
		return;
	case 8:
	case 9:
	case 10:
	case 11:
		UnitSndPlaySkillSounds(ptUnit, dwMode);
		return;
	case 12:
		UnitSndRemoveMonsterSounds(ptUnit);
		return;
	}
}

static void __fastcall UnitSndRemoveMonsterSounds(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptRecord;
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;
	DWORD dwGroup;

	if (GfxUtil100d25b0(ptUnit) != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	ptNode = *UnitSndList(ptUnit);
	while (ptNode)
	{
		hInst = ptNode->hInst;
		ptNext = ptNode->ptNext;
		dwGroup = (DWORD)SoundHdrGetGroupFirst(SoundInstGetSound(hInst));
		if (dwGroup == ptRecord->dwAttack1Sound || dwGroup == ptRecord->dwAttack2Sound || dwGroup == ptRecord->dwGetHitSound || dwGroup == ptRecord->dwAmbientSound || dwGroup == ptRecord->dwSkill1Sound || dwGroup == ptRecord->dwSkill2Sound || dwGroup == ptRecord->dwSkill3Sound || dwGroup == ptRecord->dwSkill4Sound || dwGroup == ptRecord->dwCreateSound || dwGroup == ptRecord->field_70 || dwGroup == ptRecord->field_74)
			SoundInstRemoveUnitMaybeStop(hInst, ptUnit, 1);
		ptNode = ptNext;
	}
}
static __inline void UnitSndSetLastSoundTick(UNIT *ptUnit, DWORD dwTick)
{
#line 4543
	D2ASSERT(ptUnit);
	ptUnit->field_9c = dwTick;
}

static void __fastcall UnitSndPlayDeathHitSounds(UNIT *ptUnit, DWORD dwMode)
{
	DWORD dwHitClass;
	DWORD eType;
	DWORD dwSound;
	DWORD dwSound2;
	DWORD hInst;
	UNITSNDMONSTER *ptRecord;
	UNITSNDPLAYER *ptPlayer;
	DWORD dwDelay;
	DWORD dwModeSound;
	BOOL fSpeaking;

	eType = GfxUtil100d25b0(ptUnit);
	dwHitClass = ptUnit->dwHitClass;
	UnitSndGetHitSounds(ptUnit, dwHitClass, (BOOL)dwMode, &dwSound, &dwSound2);
	hInst = SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
	SoundInstCreateOrReuse(dwSound2, ptUnit, 0, 0, 0);
	if (hInst && ptUnit == UnitGetPlayer())
		SoundInstSetVolume(hInst, 255);
	if (eType == UNIT_MONSTER && dwMode == 0)
	{
		UnitSndRemoveMonsterSounds(ptUnit);
		UnitSndPause(ptUnit, -1);
	}
	if ((dwHitClass & 240) == 160)
		return;
	fSpeaking = FALSE;
	if (eType == UNIT_MONSTER)
	{
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (ptRecord)
		{
			if (dwMode == 3 || dwMode == 13)
			{
				if (SoundInstTestUnitSpeechPlaying(ptUnit))
					fSpeaking = TRUE;
				else
				{
					dwModeSound = ptRecord->dwGetHitSound;
					dwDelay = ptRecord->dwGetHitDelay;
				}
			}
			else
			{
				dwModeSound = ptRecord->dwDeathSound;
				dwDelay = ptRecord->dwDeathDelay;
			}
			if (!fSpeaking)
			{
				if (dwModeSound)
					SoundInstCreateOrReuse(dwModeSound, ptUnit, dwDelay, 0, 0);
				if (dwModeSound == 610)
				{
					SoundInstCreateOrReuse(611, ptUnit, 106, 0, 0);
					SoundInstCreateOrReuse(612, ptUnit, 193, 0, 0);
				}
			}
		}
	}
	else if (eType == UNIT_PLAYER)
	{
		ptPlayer = UnitSndPlayer(GFXUTILUnitGetClass(ptUnit));
		if (ptPlayer)
		{
			if (dwMode == 4 || dwMode == 19)
			{
				if (SoundInstTestUnitSpeechPlaying(ptUnit))
					fSpeaking = TRUE;
				else
				{
					dwModeSound = ptPlayer->dwGetHitSound;
					dwDelay = 2;
				}
			}
			else
			{
				dwModeSound = ptPlayer->dwDeathSound;
				dwDelay = 1;
			}
			if (!fSpeaking && dwModeSound)
				SoundInstCreateOrReuse(dwModeSound, ptUnit, dwDelay, 0, 0);
		}
	}
	UnitSndSetLastSoundTick(ptUnit, GameGetFrameNumber());
	sgdwUnitSnd10145bf0 = GameGetFrameNumber();
}

static void __fastcall UnitSndPlaySkillSounds(UNIT *ptUnit, DWORD dwMode)
{
	UNITSNDMONSTER *ptRecord;
	DWORD dwTick;
	DWORD dwSound;

	if (GfxUtil100d25b0(ptUnit) != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	dwTick = GameGetFrameNumber();
	if (dwMode == 8)
		dwSound = ptRecord->dwSkill1Sound;
	else if (dwMode == 9)
		dwSound = ptRecord->dwSkill2Sound;
	else if (dwMode == 10)
		dwSound = ptRecord->dwSkill3Sound;
	else if (dwMode == 11)
		dwSound = ptRecord->dwSkill4Sound;
	else
		return;
	if (dwSound == 2101)
	{
		if (dwTick - UnitSndGetLastSoundTick(ptUnit) < 25)
			return;
	}
	else if (!dwSound)
		return;
	SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
	UnitSndSetLastSoundTick(ptUnit, GameGetFrameNumber());
	sgdwUnitSnd10145bf0 = GameGetFrameNumber();
}

void __fastcall UnitSndPlayPlayerEvent(UNIT *ptUnit, WORD wEvent)
{
	UNITSNDPLAYER *ptPlayer;
	int nEvent;
	DWORD dwSound;
	UNIT *ptAt;
	DWORD dwSong;
	DWORD dwDelay;
	BOOL fOnce;
	DWORD dwTick;

	ptPlayer = UnitSndPlayer(ptUnit->dwClassId);
	if (!ptPlayer)
		return;
	nEvent = wEvent;
	dwSound = 0;
	ptAt = ptUnit;
	if (ptUnit == UnitGetPlayer() && UnitTestNoControlUnitOrDead())
		return;
	if (nEvent >= 24 && nEvent <= 30 && !SoundInstTestUnitSpeechPlaying(ptUnit))
		dwSound = ptPlayer->field_20 + nEvent * 2 - 48;
	if (nEvent >= 31 && nEvent <= 72)
	{
		dwSong = ptPlayer->field_24 + nEvent - 31;
		if (nEvent == 33)
		{
			SoundSongScheduleQuest(3580, 0, 300, 1, dwSong, 250, 1);
			return;
		}
		if (nEvent == 32)
		{
			SoundSongScheduleQuest(3578, 475, 800, 1, dwSong, 525, 1);
			return;
		}
		if (nEvent == 35)
		{
			SoundSongScheduleQuest(0, 0, 1500, 0, dwSong, 0, 0);
			return;
		}
		if (nEvent == 31)
		{
			SoundSongScheduleQuest(3577, 0, 475, 0, dwSong, 425, 1);
			return;
		}
		if (nEvent == 48)
		{
			SoundSongScheduleQuest(3585, 475, 1100, 1, dwSong, 525, 1);
			return;
		}
		if (nEvent == 50)
		{
			SoundSongScheduleQuest(3586, 0, 425, 1, dwSong, 375, 1);
			return;
		}
		if (nEvent == 64)
		{
			SoundSongScheduleQuest(3584, 0, 425, 0, dwSong, 375, 1);
			return;
		}
		switch (nEvent)
		{
		case 36:
		case 38:
		case 39:
		case 40:
		case 41:
		case 42:
		case 44:
		case 45:
		case 53:
		case 54:
			dwDelay = 0;
			break;
		default:
			dwDelay = 12;
			break;
		}
		UITextShowSpeechForSound(ptUnit, SoundInstGetSound(SoundInstCreateOrReuse(dwSong, ptUnit, dwDelay, 0, 0)));
		return;
	}
	fOnce = FALSE;
	switch (nEvent)
	{
	case 18:
		dwSound = ptPlayer->field_08;
		fOnce = TRUE;
		break;
	case 20:
		dwSound = ptPlayer->field_0c;
		fOnce = TRUE;
		break;
	case 21:
		dwSound = ptPlayer->field_10;
		fOnce = TRUE;
		break;
	case 22:
		dwSound = ptPlayer->dwTradeSound;
		fOnce = TRUE;
		break;
	case 19:
		dwSound = ptPlayer->field_18;
		fOnce = TRUE;
		break;
	case 23:
		dwSound = ptPlayer->dwTownSkillSound;
		fOnce = TRUE;
		break;
	case 1:
		dwSound = 224;
		break;
	case 2:
		dwSound = 7;
		ptAt = NULL;
		break;
	case 3:
		dwSound = 9;
		ptAt = NULL;
		break;
	case 4:
		dwSound = 10;
		ptAt = NULL;
		break;
	case 5:
		dwSound = 11;
		ptAt = NULL;
		break;
	case 6:
		dwSound = 12;
		ptAt = NULL;
		break;
	case 7:
		dwSound = 1729;
		break;
	case 8:
		dwSound = 1730;
		break;
	case 9:
		dwSound = 8;
		break;
	case 11:
		dwSound = 218;
		break;
	}
	if (fOnce && SoundInstTestUnitSpeechPlaying(ptUnit))
		return;
	if (!dwSound)
		return;
	if (fOnce)
	{
		dwTick = GameGetFrameNumber();
		if (dwSound == sgdwUnitSnd10145bfc && dwTick - sgdwUnitSnd10145bf8 < 75)
			return;
		sgdwUnitSnd10145bf8 = dwTick;
		sgdwUnitSnd10145bfc = dwSound;
	}
	UITextShowSpeechForSound(ptUnit, SoundInstGetSound(SoundInstCreateOrReuse(dwSound, ptAt, 0, 0, 0)));
}

void __fastcall UnitSndPlayEventById(DWORD dwId, BYTE bType, WORD wEvent)
{
	UNIT *ptUnit;
	UNITSNDMONSTER *ptRecord;
	DWORD hInst;

	ptUnit = UnitGetFromId(dwId, bType);
	if (!ptUnit)
		return;
	switch (wEvent)
	{
	case 10:
		hInst = SoundInstCreateOrReuse(2082, ptUnit, 0, 0, 0);
		SoundInstSetVolume(hInst, 120);
		return;
	case 74:
		SoundInstCreateOrReuse(1976, ptUnit, 0, 0, 0);
		return;
	case 14:
		if (GFXUTILUnitGetClass(ptUnit) == 271)
			SoundInstCreateOrReuse(3447, ptUnit, 0, 0, 0);
		return;
	case 15:
		if (GfxUtil100d25b0(ptUnit) != UNIT_MONSTER)
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		SoundInstCreateOrReuse(!ptRecord ? 0 : ptRecord->field_70, ptUnit, 0, 0, 0);
		return;
	case 16:
		if (GfxUtil100d25b0(ptUnit) != UNIT_MONSTER)
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return;
		if (GameGetFrameNumber() - sgdwUnitSnd10145bf0 < 4)
			return;
		SoundInstCreateOrReuse(ptRecord->field_74, ptUnit, SoundSongRollBelow(3) + 6, 0, 0);
		ptUnit->field_9c = GameGetFrameNumber();
		sgdwUnitSnd10145bf0 = GameGetFrameNumber();
		return;
	case 17:
		SoundInstCreateOrReuse(NpcChooseSound(ptUnit, 1), UnitGetPlayer(), 0, 1, 0);
		return;
	case 12:
		SoundInstCreateOrReuse(2057, ptUnit, 0, 0, 0);
		return;
	case 13:
		SoundInstCreateOrReuse(2058, ptUnit, 0, 0, 0);
		return;
	case 73:
		SoundSongDelayQuestUnitSound(25, TRUE);
		return;
	}
	if (GfxUtil100d25b0(ptUnit) == UNIT_PLAYER)
		UnitSndPlayPlayerEvent(ptUnit, wEvent);
}

static __inline DWORD UnitSndPaused(UNIT *ptUnit)
{
#line 4598
	D2ASSERT(ptUnit);
	return ptUnit->dwSoundsPaused;
}

void __fastcall UnitSndPause(UNIT *ptUnit, int nCount)
{
	DWORD eType;
	UNITSNDMONSTER *ptRecord;
	DWORD eUnitClass;
	UNITSNDOBJECT *ptObject;
	int i;

	eType = GfxUtil100d25b0(ptUnit);
	if (UnitSndPaused(ptUnit))
	{
		if (nCount > 0)
			return;
	}
	else if (nCount < 0)
		return;
	ptUnit->dwSoundsPaused = nCount > 0;
	if (eType == UNIT_MONSTER)
	{
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		if (!ptRecord)
			return;
		SoundHdrChangeRefCount(ptRecord->dwAttack1Sound, nCount);
		SoundHdrChangeRefCount(ptRecord->dwAttack2Sound, nCount);
		SoundHdrChangeRefCount(ptRecord->dwGetHitSound, nCount);
		SoundHdrChangeRefCount(ptRecord->dwDeathSound, nCount);
		SoundHdrChangeRefCount(ptRecord->field_74, nCount);
		SoundHdrChangeRefCount(ptRecord->dwFootstepSound2, nCount);
	}
	else if (eType == UNIT_OBJECT)
	{
		eUnitClass = GFXUTILUnitGetClass(ptUnit);
#line 5821
		D2ASSERT(eUnitClass < NUM_OBJECTS);
		ptObject = sgaptUnitSndObjects[eUnitClass];
		if (!ptObject)
			return;
		for (i = 0; i < NUM_OBJECTMODES; i++)
			SoundHdrChangeRefCount(ptObject->adwSound[i], nCount);
	}
}

void __fastcall UnitSndPlayLevelSong(void)
{
	UNIT *ptPlayer;
	DWORD hRoom;
	int eLevelId;
	int nSong;
	UNITSNDLEVELSONG *ptSong;
	int i;
	DWORD dwLast;
	int fPlayed;
	BOOL fFound;

	ptPlayer = UnitGetPlayer();
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	eLevelId = (int)D2CommonDungeonRoomGetLevelId(hRoom);
#line 5858
	D2ASSERT(eLevelId < NUM_LEVEL_IDS);
	if (eLevelId == (int)sgdwUnitSnd10145c00)
		return;
	fPlayed = sganLevelSongPlayed[eLevelId];
	sgdwUnitSnd10145c00 = (DWORD)eLevelId;
	if (fPlayed)
		return;
	nSong = 0;
	fFound = FALSE;
	while (1)
	{
		ptSong = sgaptUnitSndLevelSongs[nSong];
		if (!ptSong)
			return;
		for (i = 0; i < NUM_UNITSNDSONGLEVELS && ptSong->anLevel[i]; i++)
		{
			if (ptSong->anLevel[i] == eLevelId)
			{
				fFound = TRUE;
				break;
			}
		}
		if (fFound)
			break;
		if (++nSong >= NUM_UNITSNDLEVELSONGS)
			return;
	}
	for (i = 0; i < NUM_UNITSNDSONGLEVELS && ptSong->anLevel[i]; i++)
		sganLevelSongPlayed[ptSong->anLevel[i]] = 1;
	if (ptSong->dwQuestId && !UIQuestLogTestQuestFlagsClear(ptSong->dwQuestId))
		return;
	dwLast = UnitSndGetLastSoundTick(ptPlayer);
	if (GameGetFrameNumber() - dwLast <= 62)
		return;
	if (SoundInstTestSpeechNotReleased())
		return;
	UnitSndPlayPlayerEvent(ptPlayer, ptSong->wEvent);
}

void __fastcall UnitSndPlayCreateSound(UNIT *ptUnit)
{
	DWORD dwTick;
	UNITSNDMONSTER *ptRecord;
	DWORD dwSound;

	if (GfxUtil100d25b0(ptUnit) != UNIT_MONSTER)
		return;
	dwTick = GameGetFrameNumber();
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return;
	dwSound = ptRecord->dwCreateSound;
	if (dwSound && !UnitIsDead(ptUnit) && !UnitSndGetAmbientTick(ptUnit))
	{
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
		sgdwUnitSnd10145bec = dwTick;
		ptUnit->field_a0 = dwTick;
		sgdwUnitSnd10145bf4 = SoundSongRollBetween(30, 90);
		return;
	}
	if (GFXUTILUnitGetMode(ptUnit) == 8)
		UnitSndPlaySkillSounds(ptUnit, 8);
}
