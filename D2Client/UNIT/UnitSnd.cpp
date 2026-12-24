#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\UnitSnd.cpp"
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
	{ 251, 6 },
	{ 262, 6 },
	{ 268, 6 },
	{ 274, 8 },
	{ 280, 8 },
	{ 286, 6 },
	{ 292, 8 },
	{ 268, 6 },
	{ 298, 6 },
	{ 0, 0 },
	{ 0, 0 },
	{ 0, 0 },
	{ 0, 0 },
};

static UNITSNDMONSTER sgatUnitSndMonsters[139] =
{
	{
		439, 304, 0, 5, 70, 180, 439, 304, 0, 5, 70, 180, 443, 447, 2, 1, 0, 0, 0, 0,
		0, 2874, 2, 0, 100, 0, 150, 0, 4629,
	},
	{
		504, 255, 0, 4, 100, 180, 504, 255, 0, 4, 100, 180, 509, 515, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 520, 150,
	},
	{
		532, 0, 0, 0, 100, 255, 552, 0, 0, 0, 100, 255, 537, 543, 2, 1, 0, 549, 0, 0,
		0, 1155, 2, 0, 100, 0, 150,
	},
	{
		572, 292, 0, 7, 70, 190, 572, 268, 0, 5, 70, 190, 577, 581, 2, 1, 0, 0, 0, 0,
		2720, 0, 2, 0, 100, 585, 150,
	},
	{
		555, 0, 0, 0, 100, 255, 571, 0, 0, 0, 100, 255, 559, 563, 2, 1, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 567, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 613, 617, 2, 1, 618, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150, 0, 4634,
	},
	{
		622, 0, 0, 0, 100, 255, 622, 0, 0, 0, 100, 255, 626, 633, 0, 0, 644, 0, 0, 0,
		2720, 638, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1774, 2455, 0, 0, 1802, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 668, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 667,
	},
	{
		670, 268, 5, 7, 70, 180, 670, 268, 5, 7, 70, 180, 676, 682, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 687, 150,
	},
	{
		670, 292, 5, 7, 70, 180, 670, 292, 5, 7, 70, 180, 676, 682, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 687, 150,
	},
	{
		0, 314, 0, 0, 100, 255, 0, 314, 0, 0, 100, 255, 676, 682, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 687, 150,
	},
	{
		693, 268, 5, 7, 70, 180, 693, 268, 5, 7, 70, 180, 698, 703, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150, 0, 4636,
	},
	{
		733, 304, 0, 6, 100, 120, 733, 304, 0, 10, 100, 120, 739, 745, 2, 0, 0, 0, 754, 766,
		2816, 0, 2, 0, 100, 748, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 756, 2, 1, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 2878, 1170, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150, 1166,
	},
	{
		876, 304, 0, 5, 100, 120, 876, 304, 0, 5, 100, 120, 881, 885, 2, 1, 0, 0, 0, 0,
		0, 886, 1, 6, 100, 0, 150, 0, 4640,
	},
	{
		1819, 1825, 2, 4, 100, 255, 1819, 1825, 2, 4, 100, 255, 1836, 1842, 2, 1, 0, 0, 0, 0,
		2720, 0, 3, 0, 100, 1848, 150,
	},
	{
		890, 251, 0, 5, 60, 160, 890, 251, 0, 5, 60, 160, 895, 900, 2, 1, 939, 913, 0, 0,
		2720, 0, 2, 0, 100, 907, 300, 0, 0, 917,
	},
	{
		922, 251, 3, 7, 70, 160, 922, 251, 3, 7, 70, 160, 926, 930, 2, 1, 938, 0, 0, 0,
		2720, 0, 2, 0, 100, 934, 300,
	},
	{
		941, 0, 0, 0, 100, 255, 941, 0, 0, 0, 100, 255, 945, 949, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 962,
	},
	{
		980, 0, 0, 0, 100, 255, 980, 0, 0, 0, 100, 255, 986, 991, 2, 1, 0, 0, 0, 0,
		0, 2864, 1, 0, 100, 996, 150,
	},
	{
		0, 0, 0, 10, 100, 255, 0, 0, 0, 10, 100, 255, 388, 1022, 1, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		1025, 268, 5, 8, 70, 190, 1025, 268, 5, 8, 70, 190, 1029, 1033, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		1096, 280, 0, 4, 100, 190, 1128, 0, 0, 0, 100, 255, 1101, 1107, 2, 1, 1118, 1122, 1123, 0,
		2816, 2868, 2, 0, 100, 1112, 150,
	},
	{
		1143, 251, 0, 5, 70, 120, 1143, 251, 0, 5, 70, 120, 1147, 1151, 2, 1, 0, 0, 0, 0,
		0, 1155, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1163, 2, 1, 1160, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 1159,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1170, 2, 1, 0, 1166, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 2574,
	},
	{
		1201, 0, 0, 0, 100, 255, 1201, 0, 0, 0, 100, 255, 1205, 1209, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150, 0, 4642,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1212, 2, 1, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150, 1211,
	},
	{
		1215, 251, 0, 5, 70, 120, 1215, 251, 0, 5, 70, 120, 1225, 1229, 2, 1, 1215, 0, 0, 0,
		2720, 0, 2, 0, 100, 1234, 300,
	},
	{
		1253, 0, 0, 0, 100, 255, 1253, 0, 0, 0, 100, 255, 0, 1257, 0, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		1262, 274, 6, 8, 80, 180, 1262, 274, 6, 8, 80, 180, 1268, 1274, 2, 1, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 1279, 150,
	},
	{
		1284, 0, 0, 0, 100, 255, 1284, 0, 0, 0, 100, 255, 1288, 1292, 2, 1, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150, 1293, 4644,
	},
	{
		1336, 274, 0, 6, 100, 190, 1336, 274, 0, 6, 100, 190, 1342, 1346, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 1351, 150,
	},
	{
		1356, 0, 0, 0, 100, 255, 1356, 0, 0, 0, 100, 255, 1366, 1371, 2, 1, 1361, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 1375,
	},
	{
		1376, 0, 0, 0, 100, 255, 1376, 0, 0, 0, 100, 255, 1382, 1387, 2, 1, 0, 0, 0, 0,
		2720, 0, 2, 0, 100, 1391, 300,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1394, 2, 1, 2545, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 268, 0, 6, 100, 190, 0, 268, 0, 6, 100, 190, 1774, 1781, 0, 0, 1802, 0, 0, 0,
		2720, 1792, 2, 0, 100, 0, 150,
	},
	{
		0, 1798, 0, 0, 100, 255, 0, 1798, 0, 0, 100, 255, 1774, 1781, 0, 0, 1802, 0, 0, 0,
		2720, 1792, 2, 0, 100, 0, 150,
	},
	{
		1433, 262, 0, 12, 60, 160, 1433, 262, 0, 12, 60, 160, 1437, 1441, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 1445, 150,
	},
	{
		0, 0, 0, 10, 100, 255, 0, 0, 0, 10, 100, 255, 1437, 1441, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 1445, 150,
	},
	{
		1450, 274, 0, 4, 80, 120, 1450, 274, 0, 4, 80, 120, 1456, 1461, 2, 1, 0, 0, 0, 0,
		2816, 2871, 2, 0, 100, 1466, 150,
	},
	{
		1492, 251, 0, 5, 60, 160, 1492, 251, 0, 5, 60, 160, 1498, 1504, 2, 1, 939, 0, 0, 0,
		2720, 0, 2, 0, 100, 1510, 600,
	},
	{
		1516, 0, 0, 0, 100, 100, 1516, 0, 0, 0, 100, 100, 1498, 1504, 2, 1, 939, 0, 0, 0,
		2720, 0, 2, 0, 100, 0, 150,
	},
	{
		1543, 0, 0, 5, 60, 255, 1543, 0, 0, 5, 60, 255, 1526, 1531, 2, 1, 938, 0, 0, 0,
		2720, 0, 2, 0, 100, 1537, 300,
	},
	{
		1096, 280, 0, 4, 100, 190, 1128, 0, 0, 0, 100, 255, 1101, 1107, 2, 1, 1118, 1122, 1123, 0,
		2816, 2868, 2, 0, 100, 1112, 150, 0, 4646,
	},
	{
		1582, 0, 0, 0, 100, 255, 1582, 0, 3, 0, 100, 255, 1587, 1591, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1595, 150,
	},
	{
		1609, 0, 0, 0, 100, 255, 1609, 0, 0, 0, 100, 255, 1615, 1621, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1625, 150,
	},
	{
		1636, 0, 0, 0, 100, 255, 1636, 0, 0, 0, 100, 255, 1642, 1648, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1654, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1660, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1664, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1615, 1672, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		1683, 268, 0, 5, 100, 190, 1683, 268, 0, 5, 100, 190, 1689, 1694, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 1699, 150,
	},
	{
		1705, 0, 10, 0, 100, 255, 1705, 0, 10, 0, 100, 255, 1709, 1713, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 1721,
	},
	{
		1728, 0, 0, 0, 100, 255, 1722, 0, 3, 0, 100, 255, 1734, 1740, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1746, 150,
	},
	{
		0, 268, 0, 6, 100, 190, 0, 268, 0, 6, 100, 190, 1774, 1781, 0, 0, 1802, 0, 0, 0,
		2720, 1786, 2, 0, 100, 0, 150,
	},
	{
		0, 314, 0, 4, 100, 255, 0, 314, 0, 4, 100, 255, 1774, 1781, 0, 0, 1802, 0, 0, 0,
		2720, 1786, 2, 0, 100, 0, 150,
	},
	{
		0, 1798, 0, 0, 100, 255, 0, 1798, 0, 0, 100, 255, 1774, 1781, 0, 0, 1802, 0, 0, 0,
		2720, 1786, 2, 0, 100, 0, 150,
	},
	{
		1806, 280, 0, 2, 80, 170, 1806, 280, 0, 2, 80, 170, 1812, 1816, 2, 1, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 1817, 150, 0, 4648,
	},
	{
		0, 0, 0, 7, 100, 190, 0, 0, 0, 7, 100, 190, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 2577,
	},
	{
		1806, 280, 0, 2, 80, 170, 1806, 280, 0, 2, 80, 170, 1812, 1816, 2, 1, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 1817, 150,
	},
	{
		1854, 0, 0, 0, 100, 255, 1866, 0, 0, 0, 100, 255, 1858, 1862, 5, 4, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1870, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2587, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1899, 1903, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150, 0, 4650,
	},
	{
		1904, 0, 0, 4, 100, 255, 1904, 0, 0, 4, 100, 255, 1908, 1908, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 1913,
	},
	{
		1914, 0, 0, 0, 100, 255, 1914, 0, 0, 0, 100, 255, 1919, 1923, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		1933, 0, 0, 0, 100, 255, 1933, 0, 0, 0, 100, 255, 1938, 1943, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1948, 150,
	},
	{
		1957, 274, 0, 3, 80, 120, 1957, 274, 0, 7, 80, 120, 1961, 1965, 2, 1, 0, 0, 0, 0,
		2816, 2871, 2, 0, 100, 1969, 300,
	},
	{
		1972, 0, 6, 0, 100, 255, 1972, 0, 6, 0, 100, 255, 1977, 1986, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1990, 150,
	},
	{
		1972, 0, 6, 0, 100, 255, 1972, 0, 6, 0, 100, 255, 1977, 1981, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 1990, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1994, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		1997, 268, 4, 8, 90, 120, 1997, 268, 4, 8, 90, 120, 2001, 2005, 2, 1, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 2009, 150,
	},
	{
		2267, 292, 4, 8, 100, 255, 2267, 292, 4, 8, 100, 255, 2271, 2276, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150, 2266,
	},
	{
		2013, 0, 0, 0, 100, 255, 2013, 0, 0, 0, 100, 255, 2017, 2021, 2, 1, 2030, 0, 0, 0,
		0, 0, 0, 0, 100, 2026, 150,
	},
	{
		2031, 0, 8, 0, 100, 255, 2031, 0, 8, 0, 100, 255, 2036, 2041, 2, 1, 0, 0, 0, 0,
		2720, 2046, 2, 0, 15, 0, 150,
	},
	{
		2051, 268, 0, 7, 100, 190, 2051, 268, 0, 7, 100, 190, 2056, 2061, 2, 1, 2070, 0, 0, 0,
		0, 2864, 2, 3, 100, 2065, 150,
	},
	{
		2074, 0, 0, 0, 100, 255, 2074, 0, 0, 0, 100, 255, 2079, 2085, 2, 1, 0, 0, 0, 0,
		0, 2095, 1, 0, 100, 2090, 300,
	},
	{
		2101, 0, 0, 0, 100, 255, 2101, 0, 0, 0, 100, 255, 2105, 2109, 2, 1, 2113, 2117, 0, 0,
		0, 0, 0, 0, 100, 0, 150, 2121,
	},
	{
		2122, 0, 0, 0, 100, 255, 2122, 0, 0, 0, 100, 255, 2127, 2133, 2, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 2137, 150,
	},
	{
		2142, 255, 0, 3, 60, 180, 2142, 255, 0, 6, 60, 180, 2146, 2150, 2, 1, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 2154, 150,
	},
	{
		2158, 268, 0, 5, 80, 160, 2158, 268, 0, 5, 80, 160, 2162, 2166, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 2170, 150,
	},
	{
		2187, 268, 0, 5, 80, 160, 2187, 268, 0, 5, 80, 160, 2179, 2183, 2, 1, 2174, 0, 0, 0,
		2768, 2199, 2, 0, 10, 2199, 300,
	},
	{
		2187, 268, 0, 7, 80, 160, 2187, 268, 0, 3, 80, 160, 2191, 2195, 2, 1, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 2199, 300,
	},
	{
		2203, 0, 0, 0, 100, 255, 2203, 0, 0, 0, 100, 255, 2209, 2215, 2, 1, 2227, 0, 0, 0,
		2720, 0, 2, 0, 100, 2219, 300,
	},
	{
		2203, 0, 0, 0, 100, 255, 2203, 0, 0, 0, 100, 255, 2209, 2215, 2, 1, 2227, 0, 0, 0,
		2720, 0, 2, 0, 100, 2224, 300,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 593, 2, 1, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 1243, 2, 1, 1248, 1239, 0, 0,
		0, 0, 2, 0, 100, 0, 150, 1252,
	},
	{
		0, 292, 4, 8, 100, 255, 0, 292, 4, 8, 100, 255, 2312, 2308, 2, 1, 0, 0, 0, 2317,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		768, 286, 0, 5, 80, 180, 768, 274, 0, 6, 80, 170, 779, 0, 2, 1, 784, 0, 0, 0,
		2816, 2868, 2, 0, 100, 774, 1800,
	},
	{
		816, 0, 3, 0, 100, 255, 816, 0, 3, 0, 100, 255, 0, 821, 2, 1, 0, 0, 0, 0,
		0, 1155, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 3, 0, 100, 255, 0, 0, 3, 0, 100, 255, 0, 810, 2, 1, 813, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		822, 286, 6, 3, 100, 255, 822, 286, 6, 3, 100, 255, 833, 784, 2, 1, 0, 0, 0, 0,
		2720, 0, 2, 0, 100, 828, 1600,
	},
	{
		457, 0, 0, 0, 100, 255, 458, 0, 2, 0, 100, 255, 468, 463, 2, 0, 475, 477, 476, 0,
		2816, 2874, 2, 0, 100, 0, 150, 0, 4631,
	},
	{
		457, 0, 0, 0, 100, 255, 458, 0, 2, 0, 100, 255, 468, 463, 2, 0, 475, 477, 476, 0,
		2816, 2874, 2, 0, 100, 0, 150, 0, 4633,
	},
	{
		480, 292, 2, 5, 100, 255, 480, 304, 2, 4, 100, 255, 488, 484, 2, 0, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 268, 0, 5, 100, 255, 0, 268, 0, 5, 60, 255, 2902, 2907, 2, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		492, 0, 0, 0, 100, 255, 0, 0, 0, 5, 60, 255, 388, 496, 2, 0, 500, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 4, 95, 255, 0, 0, 0, 6, 95, 255, 0, 529, 2, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		597, 304, 0, 4, 95, 255, 597, 304, 0, 6, 95, 255, 601, 605, 2, 0, 0, 0, 0, 0,
		2816, 2871, 2, 0, 100, 1279, 150,
	},
	{
		655, 0, 0, 0, 100, 255, 0, 0, 0, 5, 60, 255, 656, 661, 2, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		706, 274, 0, 3, 80, 190, 730, 0, 5, 0, 100, 190, 711, 716, 0, 0, 0, 0, 0, 0,
		2768, 0, 1, 0, 100, 720, 90,
	},
	{
		0, 0, 0, 4, 95, 255, 0, 0, 0, 6, 95, 255, 0, 1139, 2, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150, 2576,
	},
	{
		999, 274, 0, 6, 100, 190, 0, 0, 0, 6, 100, 190, 1003, 0, 0, 0, 0, 0, 0, 0,
		2816, 0, 1, 0, 100, 1013, 150,
	},
	{
		0, 0, 0, 4, 95, 255, 0, 0, 0, 6, 95, 255, 388, 1139, 1, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 100, 0, 150,
	},
	{
		1178, 0, 0, 4, 100, 190, 0, 0, 0, 0, 100, 255, 1179, 1183, 1, 1, 1174, 0, 0, 0,
		2720, 0, 2, 0, 100, 1190, 90,
	},
	{
		1298, 274, 7, 3, 100, 190, 1298, 274, 7, 3, 100, 190, 1302, 0, 2, 1, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 1324, 150,
	},
	{
		0, 268, 0, 6, 100, 190, 0, 268, 0, 6, 100, 190, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 100, 0, 150, 0, 4652,
	},
	{
		1395, 280, 0, 4, 100, 190, 1416, 1420, 0, 9, 100, 255, 1400, 1405, 2, 1, 1429, 1425, 0, 0,
		2816, 2868, 2, 0, 100, 1411, 150,
	},
	{
		1470, 251, 0, 4, 100, 190, 0, 0, 0, 0, 100, 255, 1479, 1475, 2, 1, 1485, 1491, 0, 0,
		0, 0, 0, 0, 0, 1486, 150,
	},
	{
		1549, 274, 0, 2, 80, 255, 1549, 280, 0, 2, 100, 255, 1556, 1563, 2, 1, 1570, 0, 0, 0,
		2768, 0, 2, 0, 100, 1574, 300,
	},
	{
		1749, 286, 0, 5, 100, 190, 1749, 0, 0, 0, 100, 255, 1759, 1764, 1, 1, 1749, 0, 0, 0,
		2816, 2871, 2, 0, 100, 1769, 150,
	},
	{
		1874, 0, 3, 12, 100, 190, 1874, 0, 3, 12, 100, 190, 1879, 1884, 2, 1, 0, 1889, 0, 0,
		0, 1155, 2, 0, 30, 0, 150,
	},
	{
		0, 0, 3, 12, 100, 190, 0, 0, 3, 12, 100, 190, 1302, 1163, 2, 1, 1320, 0, 0, 0,
		2816, 1332, 2, 0, 30, 0, 150,
	},
	{
		857, 255, 5, 5, 85, 150, 857, 255, 5, 5, 85, 150, 870, 0, 2, 1, 0, 0, 866, 0,
		2816, 0, 2, 0, 100, 861, 150,
	},
	{
		838, 274, 5, 4, 80, 120, 838, 274, 6, 4, 80, 120, 851, 0, 2, 1, 0, 0, 847, 0,
		2816, 2868, 2, 0, 100, 842, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2712, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 2682, 600,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2688, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 2692, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 2698, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2708, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2712, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 2716, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 666, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 705, 2, 1, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 767, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 940, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 1142, 1214, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 1213, 1214, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
		2720, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 0, 0, 0, 0,
		2816, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 0, 0, 0, 100, 255, 0, 0, 0, 0, 100, 255, 1603, 1607, 0, 0, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		0, 292, 0, 8, 100, 255, 0, 292, 0, 8, 100, 255, 1132, 1136, 0, 0, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
	{
		1040, 0, 0, 0, 100, 255, 1040, 0, 0, 0, 100, 255, 1044, 1048, 0, 0, 1049, 0, 0, 0,
		2816, 1050, 2, 0, 100, 0, 150,
	},
	{
		1054, 0, 0, 0, 100, 255, 1054, 0, 0, 0, 100, 255, 1058, 1062, 0, 0, 1063, 0, 0, 0,
		2816, 1064, 2, 0, 100, 0, 150,
	},
	{
		1068, 0, 0, 0, 100, 255, 1068, 0, 0, 0, 100, 255, 1072, 1076, 0, 0, 1077, 0, 0, 0,
		2816, 1078, 2, 0, 100, 0, 150, 2574,
	},
	{
		1082, 0, 0, 0, 100, 255, 1082, 0, 0, 0, 100, 255, 1086, 1090, 0, 0, 1091, 0, 0, 0,
		2816, 1092, 2, 0, 100, 0, 150,
	},
	{
		0, 286, 0, 5, 100, 255, 0, 286, 0, 5, 100, 255, 1194, 1198, 0, 0, 0, 0, 0, 0,
		2768, 0, 2, 0, 100, 0, 150,
	},
};
static UNITSNDOBJECT sgatUnitSndObjects[121] =
{
	{ { 0 }, 2532, 8 },
	{ { 0, 0, 2533 } },
	{ { 0, 2645 } },
	{ { 0, 2623 } },
	{ { 0, 2534 } },
	{ { 0, 0, 0, 525 } },
	{ { 0, 0, 0, 526 } },
	{ { 0, 0, 0, 528 } },
	{ { 0, 2535 } },
	{ { 0, 2540 } },
	{ { 0, 2548 } },
	{ { 0, 2570 } },
	{ { 0, 2622 } },
	{ { 0 }, 2541, 8 },
	{ { 0 }, 2574, 1, 2574, 2 },
	{ { 0, 0, 2542 } },
	{ { 0, 0, 2552 } },
	{ { 0 }, 2574, 8 },
	{ { 0 }, 2544, 8 },
	{ { 0 }, 2574, 2 },
	{ { 0 }, 2574 },
	{ { 0, 413, 414, 415, 416, 417 } },
	{ { 0, 0, 0, 0, 0, 0, 418 } },
	{ { 0, 4 } },
	{ { 0, 2545 } },
	{ { 0, 2546 } },
	{ { 0, 2546 } },
	{ { 0, 2547 } },
	{ { 0, 2548 } },
	{ { 0, 2600 } },
	{ { 0, 0, 2547 } },
	{ { 0, 2548 } },
	{ { 0, 2549 } },
	{ { 0, 2552 } },
	{ { 0, 2554 } },
	{ { 0, 407 } },
	{ { 0, 2555 } },
	{ { 0, 2556 }, 2557, 2 },
	{ { 2569, 2568 } },
	{ { 0, 2558 } },
	{ { 2560, 0, 2559 } },
	{ { 0, 2561 }, 2562, 2 },
	{ { 2564, 0, 2563 } },
	{ { 0, 2565, 0, 2565 } },
	{ { 0, 2566, 0, 2566 } },
	{ { 2567, 2567 } },
	{ { 2569, 0, 2568 } },
	{ { 0, 2601 } },
	{ { 0, 2570 } },
	{ { 0, 2571 }, 2572 },
	{ { 0 }, 2576, 8 },
	{ { 0, 2579 } },
	{ { 0, 2622 } },
	{ { 0 }, 2583, 8 },
	{ { 0, 2635 } },
	{ { 0 }, 2573, 8 },
	{ { 0, 2584, 0, 2585 } },
	{ { 0 }, 2586, 1, 2586, 2 },
	{ { 0, 2590 } },
	{ { 0, 2645 } },
	{ { 0, 2593 } },
	{ { 0 }, 2575, 8 },
	{ { 0, 34 } },
	{ { 0, 1786 } },
	{ { 0 }, 45, 8 },
	{ { 0, 2601 } },
	{ { 0, 0, 2594 } },
	{ { 0, 2543 } },
	{ { 0 }, 667, 8 },
	{ { 0, 2596 } },
	{ { 0 }, 2599, 8 },
	{ { 0, 2600 } },
	{ { 0, 2603 } },
	{ { 0, 2604 } },
	{ { 0, 2605 } },
	{ { 0, 2606 } },
	{ { 0, 2607 } },
	{ { 0, 2608 } },
	{ { 0, 2609 } },
	{ { 0, 2610 }, 2611 },
	{ { 0, 2579 } },
	{ { 0, 2612 } },
	{ { 0, 2617 } },
	{ { 0, 2618 } },
	{ { 0, 2619 } },
	{ { 0, 2620 } },
	{ { 0, 2621 } },
	{ { 0, 2622 } },
	{ { 0, 2623 } },
	{ { 0, 2624 } },
	{ { 0, 2625 } },
	{ { 0, 2626 } },
	{ { 0, 2627 } },
	{ { 0, 1981, 0, 0, 0, 1981 } },
	{ { 0, 2628 } },
	{ { 0, 2629 } },
	{ { 0, 2630 }, 45, 2 },
	{ { 0 }, 2631, 8 },
	{ { 0, 2632 } },
	{ { 0 }, 2578, 8 },
	{ { 0, 2633 } },
	{ { 0, 2636 } },
	{ { 0, 2534 } },
	{ { 0, 0, 46 }, 49, 1 },
	{ { 0, 2642 } },
	{ { 0, 0, 2643 } },
	{ { 0, 2644, 2644 } },
	{ { 0, 2662 } },
	{ { 0, 0, 0, 30 }, 2555, 4 },
	{ { 0, 2650 } },
	{ { 0 }, 2661, 1, 2661, 2 },
	{ { 0, 2651 } },
	{ { 0, 2652 } },
	{ { 0, 2653 } },
	{ { 0 }, 2654, 1 },
	{ { 0, 2658 } },
	{ { 0, 2659 } },
	{ { 0, 2663 } },
	{ { 0, 2655 } },
	{ { 0 }, 2656, 1, 2656 },
	{ { 0, 2657, 0, 0, 0, 2657 } },
};
static UNITSNDOBJECT *sgaptUnitSndObjects[578] =
{
	NULL, &sgatUnitSndObjects[24], &sgatUnitSndObjects[73], &sgatUnitSndObjects[24],
	&sgatUnitSndObjects[101], &sgatUnitSndObjects[30], &sgatUnitSndObjects[30], &sgatUnitSndObjects[2],
	&sgatUnitSndObjects[98], &sgatUnitSndObjects[101], NULL, &sgatUnitSndObjects[4],
	&sgatUnitSndObjects[55], &sgatUnitSndObjects[42], &sgatUnitSndObjects[42], &sgatUnitSndObjects[46],
	&sgatUnitSndObjects[46], &sgatUnitSndObjects[23], &sgatUnitSndObjects[23], &sgatUnitSndObjects[23],
	&sgatUnitSndObjects[23], &sgatUnitSndObjects[23], &sgatUnitSndObjects[23], &sgatUnitSndObjects[40],
	&sgatUnitSndObjects[40], &sgatUnitSndObjects[40], &sgatUnitSndObjects[56], &sgatUnitSndObjects[38],
	&sgatUnitSndObjects[60], &sgatUnitSndObjects[17], NULL, NULL,
	NULL, NULL, NULL, NULL,
	NULL, &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[14],
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[2], &sgatUnitSndObjects[40],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24],
	&sgatUnitSndObjects[101], &sgatUnitSndObjects[24], &sgatUnitSndObjects[34], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34], &sgatUnitSndObjects[33], &sgatUnitSndObjects[33], &sgatUnitSndObjects[100],
	&sgatUnitSndObjects[100], &sgatUnitSndObjects[22], &sgatUnitSndObjects[46], &sgatUnitSndObjects[46],
	&sgatUnitSndObjects[46], &sgatUnitSndObjects[70], &sgatUnitSndObjects[70], NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[46], &sgatUnitSndObjects[46],
	NULL, &sgatUnitSndObjects[72], NULL, &sgatUnitSndObjects[24],
	NULL, NULL, &sgatUnitSndObjects[13], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[73], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[24], NULL, &sgatUnitSndObjects[45],
	&sgatUnitSndObjects[45], &sgatUnitSndObjects[72], &sgatUnitSndObjects[101], &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[74], &sgatUnitSndObjects[45], &sgatUnitSndObjects[45],
	&sgatUnitSndObjects[39], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[53],
	&sgatUnitSndObjects[1], &sgatUnitSndObjects[1], &sgatUnitSndObjects[105], &sgatUnitSndObjects[105],
	&sgatUnitSndObjects[66], &sgatUnitSndObjects[72], &sgatUnitSndObjects[5], &sgatUnitSndObjects[106],
	&sgatUnitSndObjects[6], &sgatUnitSndObjects[106], &sgatUnitSndObjects[7], &sgatUnitSndObjects[106],
	&sgatUnitSndObjects[79], &sgatUnitSndObjects[99], NULL, &sgatUnitSndObjects[104],
	&sgatUnitSndObjects[72], NULL, NULL, &sgatUnitSndObjects[75],
	&sgatUnitSndObjects[76], &sgatUnitSndObjects[84], &sgatUnitSndObjects[81], &sgatUnitSndObjects[86],
	&sgatUnitSndObjects[85], &sgatUnitSndObjects[43], &sgatUnitSndObjects[106], &sgatUnitSndObjects[103],
	&sgatUnitSndObjects[106], &sgatUnitSndObjects[75], NULL, NULL,
	NULL, &sgatUnitSndObjects[106], &sgatUnitSndObjects[106], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[25], &sgatUnitSndObjects[25], &sgatUnitSndObjects[101], &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[104], &sgatUnitSndObjects[25], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[96], NULL, NULL,
	&sgatUnitSndObjects[64], &sgatUnitSndObjects[39], &sgatUnitSndObjects[34], &sgatUnitSndObjects[95],
	&sgatUnitSndObjects[104], &sgatUnitSndObjects[104], &sgatUnitSndObjects[34], &sgatUnitSndObjects[95],
	&sgatUnitSndObjects[50], &sgatUnitSndObjects[50], &sgatUnitSndObjects[50], &sgatUnitSndObjects[75],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[63], &sgatUnitSndObjects[72], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[94], &sgatUnitSndObjects[94],
	&sgatUnitSndObjects[25], &sgatUnitSndObjects[25], &sgatUnitSndObjects[33], &sgatUnitSndObjects[15],
	&sgatUnitSndObjects[15], &sgatUnitSndObjects[27], &sgatUnitSndObjects[31], &sgatUnitSndObjects[25],
	&sgatUnitSndObjects[73], &sgatUnitSndObjects[87], &sgatUnitSndObjects[88], &sgatUnitSndObjects[89],
	&sgatUnitSndObjects[90], &sgatUnitSndObjects[104], &sgatUnitSndObjects[73], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[97], &sgatUnitSndObjects[98], &sgatUnitSndObjects[82], &sgatUnitSndObjects[82],
	&sgatUnitSndObjects[54], &sgatUnitSndObjects[73], &sgatUnitSndObjects[25], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[73], NULL, &sgatUnitSndObjects[72], &sgatUnitSndObjects[91],
	&sgatUnitSndObjects[92], &sgatUnitSndObjects[87], &sgatUnitSndObjects[72], &sgatUnitSndObjects[45],
	&sgatUnitSndObjects[8], &sgatUnitSndObjects[8], NULL, NULL,
	&sgatUnitSndObjects[18], NULL, NULL, NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[84], &sgatUnitSndObjects[32],
	&sgatUnitSndObjects[32], &sgatUnitSndObjects[81], &sgatUnitSndObjects[75], NULL,
	&sgatUnitSndObjects[44], &sgatUnitSndObjects[44], &sgatUnitSndObjects[44], &sgatUnitSndObjects[75],
	&sgatUnitSndObjects[76], &sgatUnitSndObjects[83], &sgatUnitSndObjects[44], &sgatUnitSndObjects[44],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[104], &sgatUnitSndObjects[104], &sgatUnitSndObjects[19],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[25], &sgatUnitSndObjects[25], &sgatUnitSndObjects[25],
	&sgatUnitSndObjects[69], &sgatUnitSndObjects[20], &sgatUnitSndObjects[69], &sgatUnitSndObjects[9],
	&sgatUnitSndObjects[9], &sgatUnitSndObjects[72], &sgatUnitSndObjects[35], NULL,
	&sgatUnitSndObjects[57], NULL, NULL, NULL,
	NULL, NULL, NULL, &sgatUnitSndObjects[80],
	&sgatUnitSndObjects[77], &sgatUnitSndObjects[54], NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[58], NULL,
	NULL, NULL, &sgatUnitSndObjects[34], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34], &sgatUnitSndObjects[99], NULL, &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[73], &sgatUnitSndObjects[72], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], NULL, &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[24], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[104], &sgatUnitSndObjects[9], &sgatUnitSndObjects[42], &sgatUnitSndObjects[42],
	&sgatUnitSndObjects[42], &sgatUnitSndObjects[42], &sgatUnitSndObjects[46], &sgatUnitSndObjects[46],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[37], &sgatUnitSndObjects[75],
	&sgatUnitSndObjects[75], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[73],
	&sgatUnitSndObjects[97], &sgatUnitSndObjects[97], &sgatUnitSndObjects[97], &sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0], &sgatUnitSndObjects[0], &sgatUnitSndObjects[0], &sgatUnitSndObjects[0],
	&sgatUnitSndObjects[0], &sgatUnitSndObjects[0], &sgatUnitSndObjects[34], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[34], &sgatUnitSndObjects[34], &sgatUnitSndObjects[34], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[100], &sgatUnitSndObjects[106], &sgatUnitSndObjects[104],
	&sgatUnitSndObjects[104], &sgatUnitSndObjects[73], &sgatUnitSndObjects[34], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], NULL, NULL, NULL,
	NULL, &sgatUnitSndObjects[67], &sgatUnitSndObjects[41], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[17], &sgatUnitSndObjects[17], &sgatUnitSndObjects[17],
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndObjects[31], &sgatUnitSndObjects[31],
	&sgatUnitSndObjects[31], &sgatUnitSndObjects[98], &sgatUnitSndObjects[61], &sgatUnitSndObjects[61],
	&sgatUnitSndObjects[71], NULL, &sgatUnitSndObjects[48], &sgatUnitSndObjects[34],
	&sgatUnitSndObjects[49], &sgatUnitSndObjects[24], &sgatUnitSndObjects[82], &sgatUnitSndObjects[65],
	NULL, &sgatUnitSndObjects[93], &sgatUnitSndObjects[99], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[81], &sgatUnitSndObjects[80], NULL, &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[62], &sgatUnitSndObjects[100], NULL, NULL,
	&sgatUnitSndObjects[93], &sgatUnitSndObjects[93], NULL, &sgatUnitSndObjects[93],
	&sgatUnitSndObjects[93], NULL, &sgatUnitSndObjects[82], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[36], &sgatUnitSndObjects[36], &sgatUnitSndObjects[36], &sgatUnitSndObjects[36],
	&sgatUnitSndObjects[36], &sgatUnitSndObjects[27], &sgatUnitSndObjects[104], &sgatUnitSndObjects[51],
	&sgatUnitSndObjects[17], NULL, &sgatUnitSndObjects[104], &sgatUnitSndObjects[17],
	&sgatUnitSndObjects[68], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27],
	&sgatUnitSndObjects[17], &sgatUnitSndObjects[99], NULL, &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[25], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[120], NULL, &sgatUnitSndObjects[118], &sgatUnitSndObjects[118],
	&sgatUnitSndObjects[117], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[111], &sgatUnitSndObjects[111], &sgatUnitSndObjects[106], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[104], &sgatUnitSndObjects[29], &sgatUnitSndObjects[117],
	&sgatUnitSndObjects[29], &sgatUnitSndObjects[29], &sgatUnitSndObjects[17], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[17],
	NULL, NULL, NULL, &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[101], &sgatUnitSndObjects[101], NULL, NULL,
	&sgatUnitSndObjects[113], &sgatUnitSndObjects[107], NULL, &sgatUnitSndObjects[119],
	NULL, NULL, &sgatUnitSndObjects[102], &sgatUnitSndObjects[28],
	NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, &sgatUnitSndObjects[12],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[10], &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[101], &sgatUnitSndObjects[101], &sgatUnitSndObjects[101], &sgatUnitSndObjects[101],
	&sgatUnitSndObjects[72], NULL, &sgatUnitSndObjects[108], &sgatUnitSndObjects[108],
	&sgatUnitSndObjects[108], &sgatUnitSndObjects[34], NULL, &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[106], &sgatUnitSndObjects[104], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[104], &sgatUnitSndObjects[72], &sgatUnitSndObjects[106], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[120], &sgatUnitSndObjects[27], &sgatUnitSndObjects[27], &sgatUnitSndObjects[72],
	&sgatUnitSndObjects[26], &sgatUnitSndObjects[27], NULL, NULL,
	&sgatUnitSndObjects[112], &sgatUnitSndObjects[72], NULL, &sgatUnitSndObjects[104],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[106], &sgatUnitSndObjects[99], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[52], &sgatUnitSndObjects[52], &sgatUnitSndObjects[59], &sgatUnitSndObjects[106],
	&sgatUnitSndObjects[72], &sgatUnitSndObjects[72], &sgatUnitSndObjects[72], NULL,
	&sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24],
	&sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[24], &sgatUnitSndObjects[59],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[99], NULL, &sgatUnitSndObjects[104],
	&sgatUnitSndObjects[115], &sgatUnitSndObjects[71], NULL, NULL,
	&sgatUnitSndObjects[71], &sgatUnitSndObjects[116], NULL, &sgatUnitSndObjects[109],
	&sgatUnitSndObjects[105], &sgatUnitSndObjects[105], &sgatUnitSndObjects[1], &sgatUnitSndObjects[1],
	&sgatUnitSndObjects[99], &sgatUnitSndObjects[17], &sgatUnitSndObjects[99], NULL,
	&sgatUnitSndObjects[116], NULL, NULL, &sgatUnitSndObjects[99],
	&sgatUnitSndObjects[50], NULL, NULL, &sgatUnitSndObjects[110],
	&sgatUnitSndObjects[114], &sgatUnitSndObjects[100], &sgatUnitSndObjects[100], NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL,
};
static UNITSNDMONSTER *sgaptUnitSndMonsters[NUM_MONSTERCLASS] =
{
	&sgatUnitSndMonsters[55], &sgatUnitSndMonsters[55], &sgatUnitSndMonsters[55], &sgatUnitSndMonsters[55],
	&sgatUnitSndMonsters[55], &sgatUnitSndMonsters[83], &sgatUnitSndMonsters[83], &sgatUnitSndMonsters[83],
	&sgatUnitSndMonsters[83], &sgatUnitSndMonsters[83], &sgatUnitSndMonsters[4], &sgatUnitSndMonsters[4],
	&sgatUnitSndMonsters[4], &sgatUnitSndMonsters[4], &sgatUnitSndMonsters[4], &sgatUnitSndMonsters[25],
	&sgatUnitSndMonsters[25], &sgatUnitSndMonsters[25], &sgatUnitSndMonsters[25], &sgatUnitSndMonsters[18],
	&sgatUnitSndMonsters[18], &sgatUnitSndMonsters[18], &sgatUnitSndMonsters[18], &sgatUnitSndMonsters[18],
	&sgatUnitSndMonsters[79], &sgatUnitSndMonsters[79], &sgatUnitSndMonsters[79], &sgatUnitSndMonsters[79],
	&sgatUnitSndMonsters[79], &sgatUnitSndMonsters[52], &sgatUnitSndMonsters[52], &sgatUnitSndMonsters[52],
	&sgatUnitSndMonsters[52], &sgatUnitSndMonsters[52], &sgatUnitSndMonsters[54], &sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54], &sgatUnitSndMonsters[54], &sgatUnitSndMonsters[78], &sgatUnitSndMonsters[78],
	&sgatUnitSndMonsters[78], &sgatUnitSndMonsters[78], &sgatUnitSndMonsters[78], &sgatUnitSndMonsters[9],
	&sgatUnitSndMonsters[9], &sgatUnitSndMonsters[9], &sgatUnitSndMonsters[9], &sgatUnitSndMonsters[9],
	&sgatUnitSndMonsters[1], &sgatUnitSndMonsters[1], &sgatUnitSndMonsters[1], &sgatUnitSndMonsters[1],
	&sgatUnitSndMonsters[1], &sgatUnitSndMonsters[23], &sgatUnitSndMonsters[23], &sgatUnitSndMonsters[23],
	&sgatUnitSndMonsters[23], &sgatUnitSndMonsters[23], &sgatUnitSndMonsters[19], &sgatUnitSndMonsters[19],
	&sgatUnitSndMonsters[19], &sgatUnitSndMonsters[19], &sgatUnitSndMonsters[19], &sgatUnitSndMonsters[61],
	&sgatUnitSndMonsters[61], &sgatUnitSndMonsters[61], &sgatUnitSndMonsters[61], &sgatUnitSndMonsters[61],
	&sgatUnitSndMonsters[48], &sgatUnitSndMonsters[48], &sgatUnitSndMonsters[48], &sgatUnitSndMonsters[48],
	&sgatUnitSndMonsters[48], &sgatUnitSndMonsters[54], &sgatUnitSndMonsters[54], &sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[54], &sgatUnitSndMonsters[54], &sgatUnitSndMonsters[30], &sgatUnitSndMonsters[30],
	&sgatUnitSndMonsters[30], &sgatUnitSndMonsters[30], &sgatUnitSndMonsters[30], &sgatUnitSndMonsters[40],
	&sgatUnitSndMonsters[40], &sgatUnitSndMonsters[40], &sgatUnitSndMonsters[40], &sgatUnitSndMonsters[64],
	&sgatUnitSndMonsters[64], &sgatUnitSndMonsters[64], &sgatUnitSndMonsters[64], &sgatUnitSndMonsters[3],
	&sgatUnitSndMonsters[3], &sgatUnitSndMonsters[3], &sgatUnitSndMonsters[3], &sgatUnitSndMonsters[3],
	&sgatUnitSndMonsters[36], &sgatUnitSndMonsters[36], &sgatUnitSndMonsters[36], &sgatUnitSndMonsters[36],
	&sgatUnitSndMonsters[36], &sgatUnitSndMonsters[24], &sgatUnitSndMonsters[24], &sgatUnitSndMonsters[24],
	&sgatUnitSndMonsters[24], &sgatUnitSndMonsters[24], NULL, NULL,
	NULL, NULL, &sgatUnitSndMonsters[76], &sgatUnitSndMonsters[76],
	&sgatUnitSndMonsters[76], &sgatUnitSndMonsters[76], &sgatUnitSndMonsters[35], &sgatUnitSndMonsters[35],
	&sgatUnitSndMonsters[35], &sgatUnitSndMonsters[35], &sgatUnitSndMonsters[77], &sgatUnitSndMonsters[77],
	&sgatUnitSndMonsters[77], &sgatUnitSndMonsters[77], &sgatUnitSndMonsters[17], &sgatUnitSndMonsters[17],
	&sgatUnitSndMonsters[17], &sgatUnitSndMonsters[17], &sgatUnitSndMonsters[17], &sgatUnitSndMonsters[67],
	&sgatUnitSndMonsters[67], &sgatUnitSndMonsters[67], &sgatUnitSndMonsters[67], &sgatUnitSndMonsters[73],
	&sgatUnitSndMonsters[73], &sgatUnitSndMonsters[73], &sgatUnitSndMonsters[73], &sgatUnitSndMonsters[73],
	&sgatUnitSndMonsters[2], &sgatUnitSndMonsters[2], &sgatUnitSndMonsters[2], &sgatUnitSndMonsters[2],
	&sgatUnitSndMonsters[2], &sgatUnitSndMonsters[43], &sgatUnitSndMonsters[43], &sgatUnitSndMonsters[43],
	&sgatUnitSndMonsters[43], &sgatUnitSndMonsters[43], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[129], &sgatUnitSndMonsters[118], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[121],
	&sgatUnitSndMonsters[132], NULL, &sgatUnitSndMonsters[123], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[0], NULL, NULL, &sgatUnitSndMonsters[116],
	&sgatUnitSndMonsters[11], &sgatUnitSndMonsters[11], &sgatUnitSndMonsters[11], &sgatUnitSndMonsters[11],
	&sgatUnitSndMonsters[11], &sgatUnitSndMonsters[10], &sgatUnitSndMonsters[10], &sgatUnitSndMonsters[10],
	&sgatUnitSndMonsters[10], &sgatUnitSndMonsters[10], &sgatUnitSndMonsters[56], &sgatUnitSndMonsters[56],
	&sgatUnitSndMonsters[56], &sgatUnitSndMonsters[56], &sgatUnitSndMonsters[56], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[125], &sgatUnitSndMonsters[126], &sgatUnitSndMonsters[119],
	&sgatUnitSndMonsters[49], &sgatUnitSndMonsters[49], &sgatUnitSndMonsters[49], &sgatUnitSndMonsters[49],
	&sgatUnitSndMonsters[49], NULL, &sgatUnitSndMonsters[42], &sgatUnitSndMonsters[42],
	&sgatUnitSndMonsters[42], &sgatUnitSndMonsters[42], &sgatUnitSndMonsters[50], &sgatUnitSndMonsters[50],
	&sgatUnitSndMonsters[50], &sgatUnitSndMonsters[50], &sgatUnitSndMonsters[50], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[129], &sgatUnitSndMonsters[129], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[26], &sgatUnitSndMonsters[26],
	&sgatUnitSndMonsters[26], &sgatUnitSndMonsters[26], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[16],
	&sgatUnitSndMonsters[6], &sgatUnitSndMonsters[6], &sgatUnitSndMonsters[6], &sgatUnitSndMonsters[6],
	&sgatUnitSndMonsters[6], NULL, NULL, NULL,
	NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, &sgatUnitSndMonsters[117],
	&sgatUnitSndMonsters[37], &sgatUnitSndMonsters[46], NULL, NULL,
	NULL, NULL, &sgatUnitSndMonsters[53], &sgatUnitSndMonsters[82],
	&sgatUnitSndMonsters[82], &sgatUnitSndMonsters[82], &sgatUnitSndMonsters[81], &sgatUnitSndMonsters[81],
	&sgatUnitSndMonsters[81], &sgatUnitSndMonsters[81], &sgatUnitSndMonsters[33], &sgatUnitSndMonsters[13],
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[21],
	&sgatUnitSndMonsters[21], &sgatUnitSndMonsters[21], &sgatUnitSndMonsters[63], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[28], &sgatUnitSndMonsters[127], &sgatUnitSndMonsters[65], &sgatUnitSndMonsters[65],
	&sgatUnitSndMonsters[65], &sgatUnitSndMonsters[66], &sgatUnitSndMonsters[66], &sgatUnitSndMonsters[66],
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[132], &sgatUnitSndMonsters[5],
	NULL, &sgatUnitSndMonsters[117], &sgatUnitSndMonsters[132], &sgatUnitSndMonsters[132],
	&sgatUnitSndMonsters[132], &sgatUnitSndMonsters[22], &sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57], &sgatUnitSndMonsters[45], &sgatUnitSndMonsters[45],
	&sgatUnitSndMonsters[45], &sgatUnitSndMonsters[45], &sgatUnitSndMonsters[45], &sgatUnitSndMonsters[120],
	&sgatUnitSndMonsters[51], &sgatUnitSndMonsters[51], &sgatUnitSndMonsters[51], &sgatUnitSndMonsters[51],
	&sgatUnitSndMonsters[51], &sgatUnitSndMonsters[135], &sgatUnitSndMonsters[134], &sgatUnitSndMonsters[137],
	&sgatUnitSndMonsters[136], NULL, &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[1],
	&sgatUnitSndMonsters[129], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[75], &sgatUnitSndMonsters[75],
	&sgatUnitSndMonsters[75], &sgatUnitSndMonsters[74], &sgatUnitSndMonsters[74], &sgatUnitSndMonsters[74],
	&sgatUnitSndMonsters[20], &sgatUnitSndMonsters[20], &sgatUnitSndMonsters[20], &sgatUnitSndMonsters[47],
	&sgatUnitSndMonsters[47], &sgatUnitSndMonsters[47], &sgatUnitSndMonsters[71], &sgatUnitSndMonsters[71],
	&sgatUnitSndMonsters[71], NULL, NULL, NULL,
	NULL, NULL, NULL, NULL,
	NULL, &sgatUnitSndMonsters[59], NULL, NULL,
	NULL, NULL, NULL, &sgatUnitSndMonsters[56],
	&sgatUnitSndMonsters[56], NULL, NULL, &sgatUnitSndMonsters[138],
	NULL, NULL, NULL, NULL,
	NULL, NULL, &sgatUnitSndMonsters[133], &sgatUnitSndMonsters[122],
	&sgatUnitSndMonsters[14], &sgatUnitSndMonsters[14], &sgatUnitSndMonsters[14], &sgatUnitSndMonsters[14],
	&sgatUnitSndMonsters[7], &sgatUnitSndMonsters[80], &sgatUnitSndMonsters[80], &sgatUnitSndMonsters[80],
	&sgatUnitSndMonsters[70], &sgatUnitSndMonsters[70], &sgatUnitSndMonsters[70], &sgatUnitSndMonsters[27],
	&sgatUnitSndMonsters[27], &sgatUnitSndMonsters[27], &sgatUnitSndMonsters[55], &sgatUnitSndMonsters[54],
	&sgatUnitSndMonsters[15], &sgatUnitSndMonsters[72], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[138],
	&sgatUnitSndMonsters[32], &sgatUnitSndMonsters[32], &sgatUnitSndMonsters[32], &sgatUnitSndMonsters[38],
	&sgatUnitSndMonsters[39], &sgatUnitSndMonsters[83], &sgatUnitSndMonsters[8], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[124], NULL, NULL, &sgatUnitSndMonsters[31],
	&sgatUnitSndMonsters[70], &sgatUnitSndMonsters[41], &sgatUnitSndMonsters[41], &sgatUnitSndMonsters[41],
	&sgatUnitSndMonsters[41], &sgatUnitSndMonsters[138], &sgatUnitSndMonsters[138], &sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57],
	&sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57], &sgatUnitSndMonsters[57], &sgatUnitSndMonsters[34],
	&sgatUnitSndMonsters[62], &sgatUnitSndMonsters[62], &sgatUnitSndMonsters[41], &sgatUnitSndMonsters[41],
	&sgatUnitSndMonsters[44], &sgatUnitSndMonsters[44], &sgatUnitSndMonsters[44], &sgatUnitSndMonsters[44],
	&sgatUnitSndMonsters[44], NULL, &sgatUnitSndMonsters[58], &sgatUnitSndMonsters[68],
	&sgatUnitSndMonsters[69], &sgatUnitSndMonsters[128], &sgatUnitSndMonsters[29], &sgatUnitSndMonsters[43],
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[60], NULL, &sgatUnitSndMonsters[86],
	&sgatUnitSndMonsters[86], &sgatUnitSndMonsters[85], NULL, NULL,
	&sgatUnitSndMonsters[86], &sgatUnitSndMonsters[87], &sgatUnitSndMonsters[87], &sgatUnitSndMonsters[89],
	&sgatUnitSndMonsters[91], &sgatUnitSndMonsters[91], &sgatUnitSndMonsters[90], &sgatUnitSndMonsters[90],
	&sgatUnitSndMonsters[90], NULL, NULL, NULL,
	&sgatUnitSndMonsters[88], &sgatUnitSndMonsters[25], &sgatUnitSndMonsters[113], &sgatUnitSndMonsters[114],
	&sgatUnitSndMonsters[97], &sgatUnitSndMonsters[97], NULL, &sgatUnitSndMonsters[103],
	&sgatUnitSndMonsters[109], &sgatUnitSndMonsters[109], &sgatUnitSndMonsters[109], &sgatUnitSndMonsters[109],
	&sgatUnitSndMonsters[109], &sgatUnitSndMonsters[110], &sgatUnitSndMonsters[110], &sgatUnitSndMonsters[110],
	&sgatUnitSndMonsters[110], &sgatUnitSndMonsters[110], &sgatUnitSndMonsters[79], &sgatUnitSndMonsters[79],
	&sgatUnitSndMonsters[79], &sgatUnitSndMonsters[79], NULL, NULL,
	NULL, &sgatUnitSndMonsters[105], &sgatUnitSndMonsters[105], &sgatUnitSndMonsters[105],
	&sgatUnitSndMonsters[105], &sgatUnitSndMonsters[105], &sgatUnitSndMonsters[105], &sgatUnitSndMonsters[105],
	&sgatUnitSndMonsters[105], &sgatUnitSndMonsters[112], &sgatUnitSndMonsters[112], &sgatUnitSndMonsters[112],
	&sgatUnitSndMonsters[112], &sgatUnitSndMonsters[112], &sgatUnitSndMonsters[112], &sgatUnitSndMonsters[112],
	&sgatUnitSndMonsters[112], &sgatUnitSndMonsters[111], &sgatUnitSndMonsters[111], &sgatUnitSndMonsters[111],
	&sgatUnitSndMonsters[111], &sgatUnitSndMonsters[111], &sgatUnitSndMonsters[111], &sgatUnitSndMonsters[111],
	&sgatUnitSndMonsters[111], &sgatUnitSndMonsters[111], &sgatUnitSndMonsters[111], &sgatUnitSndMonsters[107],
	&sgatUnitSndMonsters[107], &sgatUnitSndMonsters[107], &sgatUnitSndMonsters[107], &sgatUnitSndMonsters[107],
	NULL, NULL, NULL, NULL,
	NULL, NULL, NULL, NULL,
	&sgatUnitSndMonsters[104], &sgatUnitSndMonsters[104], &sgatUnitSndMonsters[104], &sgatUnitSndMonsters[104],
	&sgatUnitSndMonsters[104], &sgatUnitSndMonsters[99], &sgatUnitSndMonsters[99], &sgatUnitSndMonsters[99],
	&sgatUnitSndMonsters[99], &sgatUnitSndMonsters[102], &sgatUnitSndMonsters[102], &sgatUnitSndMonsters[102],
	&sgatUnitSndMonsters[102], &sgatUnitSndMonsters[102], &sgatUnitSndMonsters[98], &sgatUnitSndMonsters[98],
	&sgatUnitSndMonsters[98], &sgatUnitSndMonsters[98], &sgatUnitSndMonsters[98], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130],
	NULL, NULL, NULL, NULL,
	&sgatUnitSndMonsters[130], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[133], &sgatUnitSndMonsters[133],
	&sgatUnitSndMonsters[22], &sgatUnitSndMonsters[22], &sgatUnitSndMonsters[106], &sgatUnitSndMonsters[130],
	&sgatUnitSndMonsters[101], &sgatUnitSndMonsters[100], &sgatUnitSndMonsters[100], &sgatUnitSndMonsters[100],
	&sgatUnitSndMonsters[100], &sgatUnitSndMonsters[100], &sgatUnitSndMonsters[130], &sgatUnitSndMonsters[133],
	&sgatUnitSndMonsters[133], NULL, NULL, NULL,
	&sgatUnitSndMonsters[95], &sgatUnitSndMonsters[95], &sgatUnitSndMonsters[95], &sgatUnitSndMonsters[92],
	&sgatUnitSndMonsters[93], NULL, &sgatUnitSndMonsters[108], &sgatUnitSndMonsters[108],
	&sgatUnitSndMonsters[108], &sgatUnitSndMonsters[108], &sgatUnitSndMonsters[108], &sgatUnitSndMonsters[74],
	&sgatUnitSndMonsters[74], &sgatUnitSndMonsters[74], &sgatUnitSndMonsters[74], &sgatUnitSndMonsters[74],
	&sgatUnitSndMonsters[115], &sgatUnitSndMonsters[80], &sgatUnitSndMonsters[32], &sgatUnitSndMonsters[92],
	&sgatUnitSndMonsters[133], &sgatUnitSndMonsters[133], &sgatUnitSndMonsters[96], &sgatUnitSndMonsters[96],
	&sgatUnitSndMonsters[96], &sgatUnitSndMonsters[96], &sgatUnitSndMonsters[96], NULL,
	NULL, NULL, &sgatUnitSndMonsters[92], &sgatUnitSndMonsters[94],
	&sgatUnitSndMonsters[94], &sgatUnitSndMonsters[94], NULL,
};
static UNITSNDPLAYER sgtUnitSndAmazon = { 2878, 2883, 2953, 2957, 2955, 2934, 2936, 2959, 2937, 2961, 2768 };
static UNITSNDPLAYER sgtUnitSndBarbarian = { 2902, 2907, 3031, 3035, 3033, 3012, 3014, 3037, 3015, 3039, 2816 };
static UNITSNDPLAYER sgtUnitSndNecromancer = { 2894, 2899, 3109, 3113, 3111, 3090, 3092, 3115, 3093, 3117, 2720 };
static UNITSNDPLAYER sgtUnitSndPaladin = { 2886, 2891, 3187, 3191, 3189, 3168, 3170, 3193, 3171, 3195, 2768 };
static UNITSNDPLAYER sgtUnitSndSorceress = { 2910, 2915, 3265, 3269, 3267, 3246, 3248, 3271, 3249, 3273, 2720 };
static UNITSNDPLAYER sgtUnitSndAssassin = { 2918, 2923, 3343, 3347, 3345, 3324, 3326, 3349, 3327, 3351, 2720 };
static UNITSNDPLAYER sgtUnitSndDruid = { 2926, 2931, 3421, 3425, 3423, 3402, 3404, 3427, 3405, 3429, 2720 };
static UNITSNDPLAYER *sgaptUnitSndPlayers[NUM_PLAYERCLASS] =
{
	&sgtUnitSndAmazon, &sgtUnitSndSorceress, &sgtUnitSndNecromancer, &sgtUnitSndPaladin,
	&sgtUnitSndBarbarian, &sgtUnitSndDruid, &sgtUnitSndAssassin,
};
static UNITSNDLEVELSONG sgatUnitSndLevelSongs[14] =
{
	{ { 17 }, 2, 37 },
	{ { 34, 35, 36, 37 }, 6, 39 },
	{ { 8, 9, 10, 11, 12, 13, 14, 15, 16 }, 1, 40 },
	{ { 29, 30, 31 }, 6, 41 },
	{ { 26, 27 }, 3, 42 },
	{ { 20, 21, 22, 23, 24, 25 }, 5, 43 },
	{ { 38 }, 6, 45 },
	{ { 2, 3, 4, 5, 6, 7 }, 1, 46 },
	{ { 74 }, 12, 54 },
	{ { 58 }, 13, 55 },
	{ { 110 }, 31, 75 },
	{ { 120 }, 35, 77 },
	{ { 121 }, 34, 76 },
	{ { 132 }, 36, 78 },
};
static UNITSNDLEVELSONG *sgaptUnitSndLevelSongs[15] =
{
	&sgatUnitSndLevelSongs[0], &sgatUnitSndLevelSongs[1], &sgatUnitSndLevelSongs[2], &sgatUnitSndLevelSongs[3],
	&sgatUnitSndLevelSongs[4], &sgatUnitSndLevelSongs[5], &sgatUnitSndLevelSongs[6], &sgatUnitSndLevelSongs[7],
	&sgatUnitSndLevelSongs[8], &sgatUnitSndLevelSongs[9], &sgatUnitSndLevelSongs[10], &sgatUnitSndLevelSongs[11],
	&sgatUnitSndLevelSongs[12], &sgatUnitSndLevelSongs[13], NULL,
};
int sganLevelSongPlayed[133] = {0};
DWORD sgdwUnitSnd10145bec = 0;
DWORD sgdwUnitSnd10145bf0 = 0;
DWORD sgdwUnitSnd10145bf4 = 0;
DWORD sgdwUnitSnd10145bf8 = 0;
DWORD sgdwUnitSnd10145bfc = 0;
DWORD sgdwUnitSnd10145c00 = 0;

void __fastcall UnitSndGetHitSounds(UNIT *ptUnit, DWORD dwHitClass, BOOL fHit, DWORD *pdwSound, DWORD *pdwSound2);
int __fastcall UnitSndGetFloorKind(UNIT *ptUnit);
static void __fastcall UnitSndSetAmbientTick(UNIT *ptUnit, DWORD dwTick);

#define NUM_LEVEL_IDS			133

static __inline DWORD UnitSndGetGfxClass(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = UnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		SkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return dwClass;
}

static __inline DWORD UnitSndGetGfxType(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = UnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		SkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return eType;
}

static __inline DWORD UnitSndGetGfxMode(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = UnitGetAnimMode(ptUnit);

	if (eType == UNIT_PLAYER)
		SkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return dwMode;
}

static inline void UnitSndSetLastSoundTick(UNIT *ptUnit, DWORD dwTick);
static UNITSNDMONSTER *__fastcall UnitSndGetMonsterRecord(UNIT *ptUnit);
static UNITSNDNODE **__fastcall UnitSndList(UNIT *ptUnit);
static __inline void __fastcall UnitSndSetModeTaken(UNIT *ptUnit, BOOL fTaken);
static __inline void __fastcall UnitSndSetLastMode(UNIT *ptUnit, DWORD dwMode);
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
#line 5006
	D2ASSERT(eUnitClass < NUM_PLAYERCLASS);
	return sgaptUnitSndPlayers[eUnitClass];
}

DWORD __fastcall UnitSndGetHitClassSound(UNIT *ptUnit, DWORD dwHitClass)
{
	int eHitClassBase;

#line 5037
	D2ASSERT(ptUnit);
	eHitClassBase = (int)(dwHitClass & 15);
#line 5041
	D2ASSERT(eHitClassBase >= EHITCLASS_NONE && eHitClassBase < NUM_EHITCLASSES);
	return sgatHitClassSounds[eHitClassBase].dwSound;
}

DWORD __fastcall UnitSndCalcHitClassLength(UNIT *ptUnit, DWORD dwHitClass)
{
	int eHitClassBase;
	DWORD dwRate;

#line 5052
	D2ASSERT(ptUnit);
	eHitClassBase = (int)(dwHitClass & 15);
#line 5056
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

#line 5075
	D2ASSERT(ptUnit);
	{
		eType = UnitSndGetGfxType(ptUnit);
		*pdwSound = 0;
		*pdwSound2 = 0;
		if (eType == UNIT_MONSTER && ((MONSTATS *)MonsterTblsGetStats(UnitSndGetGfxClass(ptUnit)))->bIsCritter)
			return;
		dwHigh = dwHitClass & 240;
		switch (dwHitClass & 15)
		{
		case 1:
			*pdwSound = 321;
			break;
		case 8:
		case 9:
			*pdwSound = 329;
			break;
		case 6:
		case 7:
			*pdwSound = 335;
			break;
		case 2:
		case 3:
		case 4:
		case 5:
			*pdwSound = 341;
			break;
		case 10:
		case 11:
			*pdwSound = 347;
			break;
		case 12:
			*pdwSound = 325;
			break;
		}
		switch (dwHigh)
		{
		case 32:
			*pdwSound2 = *pdwSound ? 356 : 353;
			break;
		case 48:
			if (!*pdwSound)
			{
				*pdwSound2 = 359;
				break;
			}
			if (eType == UNIT_PLAYER)
			{
				if (!fHit)
					break;
			}
			else if (eType == UNIT_MONSTER && !fHit)
				break;
			*pdwSound2 = 362;
			break;
		case 64:
			*pdwSound2 = *pdwSound ? 372 : 368;
			break;
		case 80:
			if (!*pdwSound)
			{
				*pdwSound2 = 376;
				break;
			}
			if (eType == UNIT_PLAYER)
			{
				if (!fHit)
					break;
			}
			else if (eType == UNIT_MONSTER && !fHit)
				break;
			*pdwSound2 = 376;
			break;
		case 16:
			if (*pdwSound)
				*pdwSound2 = 379;
			break;
		case 96:
			*pdwSound2 = 382;
			break;
		case 112:
			*pdwSound2 = 395;
			break;
		case 128:
			*pdwSound2 = 2390;
			break;
		case 176:
			*pdwSound2 = 391;
			break;
		}
	}
}

DWORD __fastcall UnitSndGetHitClassGroup(UNIT *ptUnit, DWORD dwHitClass)
{
	DWORD dwSound;

#line 5207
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
		dwSound = 398;
		break;
	case 10:
	case 11:
		dwSound = 401;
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

#line 5270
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

#line 5298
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
		return 6;
	if (wFlags & 1024)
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
	if (ptEnviron && ptEnviron->nMaterial1 > 0 && ptEnviron->nMaterial1 < 7)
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

	eType = UnitSndGetGfxType(ptUnit);
	if (eType == UNIT_PLAYER)
		dwSound = UnitSndPlayer(UnitSndGetGfxClass(ptUnit))->dwFootstepSound;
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
	case 6:
		dwSound += 20;
		break;
	case 5:
		dwSound += 16;
		break;
	}
	if (fRun)
		dwSound += 24;
	return dwSound;
}

static inline DWORD UnitSndLastStep(UNIT *ptUnit)
{
#line 5430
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

	eType = UnitSndGetGfxType(ptUnit);
	dwMode = UnitSndGetGfxMode(ptUnit);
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

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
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

static inline BYTE UnitSndModeTaken(UNIT *ptUnit)
{
#line 5342
	D2ASSERT(ptUnit);
	return ptUnit->field_90;
}

static __inline DWORD UnitSndGetLastMode(UNIT *ptUnit)
{
#line 5364
	D2ASSERT(ptUnit);
	return ptUnit->field_94;
}

static __inline UNITSNDOBJECT *UnitSndObject(UNIT *ptUnit, int nMode)
{
	DWORD eUnitClass;

	eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 5821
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

static DWORD UnitSndGetObjectSound(UNIT *ptUnit, int nMode)
{
	DWORD eUnitClass;
	UNITSNDOBJECT *ptObject;
	DWORD dwSound;

	eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 5841
	D2ASSERT(eUnitClass < NUM_OBJECTS && nMode < NUM_OBJECTMODES);
	ptObject = sgaptUnitSndObjects[eUnitClass];
	dwSound = 0;
	if (ptObject)
	{
		if (eUnitClass == 61)
			dwSound = sgatUnitSndObjects[21].adwSound[nMode];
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

static __inline void UnitSndPlayGibbetSound(UNIT *ptUnit)
{
	if (UnitGetProximityMetric(ptUnit, UnitGetPlayer()) < 20)
	{
		SoundInstCreateOrReuse(3671, ptUnit, 0, 0, 0);
		ptUnit->field_a0 = GameGetFrameNumber();
	}
}

static __inline BOOL UnitSndIsInTown(UNIT *ptUnit)
{
	DWORD hRoom;

	hRoom = UnitGetPathRoom(ptUnit);
	return hRoom && DungeonRoomIsTown(hRoom);
}

static __inline BOOL UnitSndIsIdleMode(int nMode)
{
	return nMode == 1 || nMode == 2 || nMode == 15;
}

static __inline BOOL UnitSndIsClassIdleMode(DWORD dwBase, int nMode)
{
	return (dwBase == 110 && nMode == 8) ? TRUE : (dwBase == 136 && nMode == 11);
}

static __inline DWORD UnitSndGetAmbientSound(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptRecord;

	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	if (!ptRecord)
		return 0;
	return ptRecord->dwAmbientSound;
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
	DWORD dwBase;
	BOOL fIdle;

	nMode = (int)UnitSndGetGfxMode(ptUnit);
	if (UnitSndGetGfxType(ptUnit) == UNIT_OBJECT)
	{
		if (UnitSndGetGfxClass(ptUnit) == 26 && nMode == 0 && !UnitSndGetAmbientTick(ptUnit))
			UnitSndPlayGibbetSound(ptUnit);
		if (UnitSndModeTaken(ptUnit) && nMode == (int)UnitSndGetLastMode(ptUnit))
			return;
		dwSound = UnitSndGetObjectSound(ptUnit, nMode);
		if (dwSound)
			UnitSndPlayObjectSound(ptUnit, dwSound);
		else
			UnitSndRemoveLoopInstances(ptUnit);
		fAlways = FALSE;
		if (UnitSndGetGfxClass(ptUnit) == 59)
			fAlways = TRUE;
		if (UnitSndModeTaken(ptUnit) || fAlways)
		{
			int nPrev = (int)UnitSndGetLastMode(ptUnit);
			ptObject = UnitSndObject(ptUnit, nMode);
			if (ptObject && !(ptObject == &sgatUnitSndObjects[106] && nPrev > nMode))
			{
				dwSound = ptObject->adwSound[nMode];
				if (dwSound)
					SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
			}
		}
		UnitSndSetModeTaken(ptUnit, TRUE);
		UnitSndSetLastMode(ptUnit, (DWORD)nMode);
	}
	else if (UnitSndGetGfxType(ptUnit) == UNIT_MONSTER)
	{
		dwBase = MonsterUnitGetTypeLocalIndex(ptUnit);
		fIdle = FALSE;
		if (UnitSndIsIdleMode(nMode))
			fIdle = TRUE;
		if (UnitSndIsClassIdleMode(dwBase, nMode))
			fIdle = TRUE;
		if (!fIdle)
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

	eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 5016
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
#line 5243
	D2ASSERT(ptUnit);
	return (UNITSNDNODE **)&ptUnit->field_98;
}

static __inline void __fastcall UnitSndSetModeTaken(UNIT *ptUnit, BOOL fTaken)
{
#line 5353
	D2ASSERT(ptUnit);
	ptUnit->field_90 = (BYTE)fTaken;
}

static __inline void __fastcall UnitSndSetLastMode(UNIT *ptUnit, DWORD dwMode)
{
#line 5375
	D2ASSERT(ptUnit);
	ptUnit->field_94 = dwMode;
}

static DWORD __fastcall UnitSndGetLastSoundTick(UNIT *ptUnit)
{
#line 5386
	D2ASSERT(ptUnit);
	return ptUnit->field_9c;
}

static DWORD __fastcall UnitSndGetAmbientTick(UNIT *ptUnit)
{
#line 5408
	D2ASSERT(ptUnit);
	return ptUnit->field_a0;
}

static void __fastcall UnitSndSetAmbientTick(UNIT *ptUnit, DWORD dwTick)
{
#line 5419
	D2ASSERT(ptUnit);
	ptUnit->field_a0 = dwTick;
}

static __inline void UnitSndFadeAmbientSound(UNIT *ptUnit)
{
	UNITSNDMONSTER *ptOwn;
	UNITSNDNODE *ptNode;
	UNITSNDNODE *ptNext;
	DWORD hInst;
	int nIdle;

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
}

void __fastcall UnitSndPlayHitSounds(UNIT *ptUnit, DWORD dwMode, BOOL fDelay)
{
	DWORD dwHitClass;
	DWORD dwSound;
	DWORD dwDelay;
	UNITSNDMONSTER *ptRecord;
	DWORD dwChance;
	BOOL fPlay;
	DWORD hInst;
	DWORD dwSound2;
	DWORD dwDelay2;
	DWORD dwVolume;
	DWORD dwRate;
	DWORD eType;

	eType = UnitSndGetGfxType(ptUnit);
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
		UnitSndFadeAmbientSound(ptUnit);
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

	eType = UnitSndGetGfxType(ptUnit);
	dwClass = UnitSndGetGfxClass(ptUnit);
	if (!fMode)
		dwMode = UnitSndGetGfxMode(ptUnit);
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
		case 16:
			if (dwClass == 6)
				UnitSndPlayHitSounds(ptUnit, 16, TRUE);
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
			if (dwClass == 6)
				SoundInstCreateOrReuse(255, ptUnit, 4, 0, 0);
			else
				SoundInstCreateOrReuse(255, ptUnit, 0, 0, 0);
			break;
		}
		return;
	}
	if (eType != UNIT_MONSTER)
		return;
	ptRecord = UnitSndGetMonsterRecord(ptUnit);
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (hSkill)
		dwSkill = D2CommonSkillsGetNodeType(hSkill);
	else
		dwSkill = 319;
	if (dwMode == 14)
	{
		if (ptRecord == &sgatUnitSndMonsters[3])
			dwMode = 4;
		if (ptRecord == &sgatUnitSndMonsters[5] && dwSkill == 167)
			dwMode = 8;
		if (ptRecord == &sgatUnitSndMonsters[13] && dwSkill == 198)
			SoundInstCreateOrReuse(765, ptUnit, 0, 0, 0);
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

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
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

	eType = UnitSndGetGfxType(ptUnit);
	dwHitClass = ptUnit->dwHitClass;
	if (eType == UNIT_MONSTER && StatsGetState(ptUnit, 146))
		return;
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
				if (dwModeSound == 745)
				{
					SoundInstCreateOrReuse(746, ptUnit, 106, 0, 0);
					SoundInstCreateOrReuse(747, ptUnit, 193, 0, 0);
				}
			}
		}
	}
	else if (eType == UNIT_PLAYER)
	{
		ptPlayer = UnitSndPlayer(UnitSndGetGfxClass(ptUnit));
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

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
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
	if (dwSound == 2692)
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
	if (nEvent >= 24 && nEvent <= 31 && !SoundInstTestUnitSpeechPlaying(ptUnit))
		dwSound = ptPlayer->field_20 + nEvent * 2 - 48;
	if (nEvent >= 32 && nEvent <= 82)
	{
		dwSong = ptPlayer->field_24 + nEvent - 32;
		if (nEvent == 34)
		{
			SoundSongScheduleQuest(4687, 0, 300, 1, dwSong, 250, 1);
			return;
		}
		if (nEvent == 33)
		{
			SoundSongScheduleQuest(4685, 475, 800, 1, dwSong, 525, 1);
			return;
		}
		if (nEvent == 36)
		{
			SoundSongScheduleQuest(0, 0, 1500, 0, dwSong, 0, 0);
			return;
		}
		if (nEvent == 32)
		{
			SoundSongScheduleQuest(4684, 0, 475, 0, dwSong, 425, 1);
			return;
		}
		if (nEvent == 49)
		{
			SoundSongScheduleQuest(4692, 475, 1100, 1, dwSong, 525, 1);
			return;
		}
		if (nEvent == 51)
		{
			SoundSongScheduleQuest(4693, 0, 425, 1, dwSong, 375, 1);
			return;
		}
		if (nEvent == 65)
		{
			SoundSongScheduleQuest(4691, 0, 425, 0, dwSong, 375, 1);
			return;
		}
		if (nEvent == 74)
		{
			SoundSongScheduleQuest(4694, 0, 475, 0, dwSong, 325, 1);
			return;
		}
		if (nEvent == 79)
		{
			SoundSongScheduleQuest(4697, 0, 500, 1, dwSong, 475, 1);
			return;
		}
		if (nEvent == 81)
		{
			SoundSongScheduleQuest(4696, 0, 550, 1, dwSong, 400, 1);
			return;
		}
		if (nEvent == 82)
		{
			SoundSongScheduleQuest(4695, 0, 525, 1, dwSong, 425, 1);
			return;
		}
		switch (nEvent)
		{
		case 37:
		case 39:
		case 40:
		case 41:
		case 42:
		case 43:
		case 45:
		case 46:
		case 54:
		case 55:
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
		dwSound = 235;
		break;
	case 2:
		dwSound = 7;
		ptAt = NULL;
		break;
	case 3:
		dwSound = 10;
		ptAt = NULL;
		break;
	case 4:
		dwSound = 11;
		ptAt = NULL;
		break;
	case 5:
		dwSound = 12;
		ptAt = NULL;
		break;
	case 6:
		dwSound = 13;
		ptAt = NULL;
		break;
	case 7:
		dwSound = 2230;
		break;
	case 8:
		dwSound = 2231;
		break;
	case 9:
		dwSound = 9;
		break;
	case 11:
		dwSound = 228;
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
	case 89:
		SoundInstCreateOrReuse(4379, ptUnit, 0, 0, 0);
		return;
	case 10:
		hInst = SoundInstCreateOrReuse(2673, ptUnit, 0, 0, 0);
		SoundInstSetVolume(hInst, 120);
		return;
	case 92:
		SoundInstCreateOrReuse(2553, ptUnit, 0, 0, 0);
		return;
	case 83:
		if (UnitSndGetGfxClass(ptUnit) == 271)
		{
			SoundInstCreateOrReuse(4615, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4615);
		}
		else
		{
			SoundInstCreateOrReuse(4625, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4625);
		}
		break;
	case 84:
		if (UnitSndGetGfxClass(ptUnit) == 271)
		{
			SoundInstCreateOrReuse(4612, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4612);
		}
		else
		{
			SoundInstCreateOrReuse(4616, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4616);
		}
		break;
	case 85:
		if (UnitSndGetGfxClass(ptUnit) == 271)
		{
			SoundInstCreateOrReuse(4613, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4613);
		}
		else
		{
			SoundInstCreateOrReuse(4619, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4619);
		}
		break;
	case 86:
		if (UnitSndGetGfxClass(ptUnit) == 271)
		{
			SoundInstCreateOrReuse(4614, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4614);
		}
		else
		{
			SoundInstCreateOrReuse(4622, ptUnit, 0, 0, 0);
			UITextShowSpeechForSound(ptUnit, 4622);
		}
		break;
	case 14:
		if (UnitSndGetGfxClass(ptUnit) == 271)
			SoundInstCreateOrReuse(4290, ptUnit, 0, 0, 0);
		return;
	case 15:
		if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
			return;
		ptRecord = UnitSndGetMonsterRecord(ptUnit);
		SoundInstCreateOrReuse(!ptRecord ? 0 : ptRecord->field_70, ptUnit, 0, 0, 0);
		return;
	case 16:
		if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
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
		SoundInstCreateOrReuse(2634, ptUnit, 0, 0, 0);
		return;
	case 13:
		SoundInstCreateOrReuse(2635, ptUnit, 0, 0, 0);
		return;
	case 91:
		SoundSongDelayQuestUnitSound(25, TRUE);
		return;
	case 90:
		SoundInstCreateOrReuse(8, UnitGetPlayer(), 0, 0, 0);
		return;
	}
	if (ptUnit->eType == UNIT_PLAYER)
		UnitSndPlayPlayerEvent(ptUnit, wEvent);
}

static inline DWORD UnitSndPaused(UNIT *ptUnit)
{
#line 5452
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

	eType = UnitSndGetGfxType(ptUnit);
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
		eUnitClass = UnitSndGetGfxClass(ptUnit);
#line 6777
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
#line 6814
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

static inline void UnitSndSetLastSoundTick(UNIT *ptUnit, DWORD dwTick)
{
#line 5397
	D2ASSERT(ptUnit);
	ptUnit->field_9c = dwTick;
}

void __fastcall UnitSndPlayCreateSound(UNIT *ptUnit)
{
	DWORD dwTick;
	UNITSNDMONSTER *ptRecord;
	DWORD dwSound;

	if (UnitSndGetGfxType(ptUnit) != UNIT_MONSTER)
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
	if (UnitSndGetGfxMode(ptUnit) == 8)
		UnitSndPlaySkillSounds(ptUnit, 8);
}
