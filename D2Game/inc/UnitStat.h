#ifndef UNITSTAT_H
#define UNITSTAT_H

inline void __fastcall UnitStatSet(UNIT *hUnit, int nStat, int nValue)
{
	if (!hUnit)
		return;
	if (nValue < 0)
	{
		StatsUnitSetValue(hUnit, nStat, 0);
		return;
	}
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (nStat)
		{
		case 14:
			if (nValue > (int)UnitCalcGoldLimit(hUnit))
			{
				StatsUnitSetValue(hUnit, 14, 0);
				return;
			}
			break;
		case 15:
			if (nValue > (int)UnitCalcGoldBankLimit(hUnit))
			{
				StatsUnitSetValue(hUnit, 15, 0);
				return;
			}
			break;
		}
	}
	StatsUnitSetValue(hUnit, nStat, nValue);
}

inline void __fastcall UnitStatAdd(UNIT *hUnit, int nStat, int nValue)
{
	int nNew;

	if (!hUnit)
		return;
	nNew = StatsUnitGetValue(hUnit, nStat) + nValue;
	if (nNew < 0)
	{
		StatsUnitSetValue(hUnit, nStat, 0);
		return;
	}
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (nStat)
		{
		case 14:
			if (nNew > (int)UnitCalcGoldLimit(hUnit))
			{
				StatsUnitSetValue(hUnit, 14, 0);
				return;
			}
			break;
		case 15:
			if (nNew > (int)UnitCalcGoldBankLimit(hUnit))
			{
				StatsUnitSetValue(hUnit, 15, 0);
				return;
			}
			break;
		}
	}
	StatsUnitAddValue(hUnit, nStat, nValue);
}

#endif
