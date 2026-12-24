#ifndef D2RE_D2LANG_LINKNAMES_H
#define D2RE_D2LANG_LINKNAMES_H

/* FIT: the compiler orders uninitialised variables by a hash of their names. These suffixes, found by search, give the original's order;
   the real names are not known. Every other suffix is out: no byte needs it. */

#define sgwSysMapCount sgwSysMapCount_eeq
#define sgptSysMapPairs sgptSysMapPairs_c
#define sgpbLeadRanges sgpbLeadRanges_sof
#define sgszSysMapName sgszSysMapName_zu
#define sgbNumLeadRanges sgbNumLeadRanges_xtk
#define sgwSuffixTrillions sgwSuffixTrillions_ax9
#define sgwSuffixThousands sgwSuffixThousands_k1
#define sgwSuffixBillions sgwSuffixBillions_cruo
#define sgptMissing sgptMissing_ppe
#define sghStringTable sghStringTable_i82u
#define sgpUnicode sgpUnicode_aah
#define sgpUnicodeText sgpUnicodeText_olu4
#define sghPatchStringTable sghPatchStringTable_g4a
#define sgpPatchUnicode sgpPatchUnicode_mpjm
#define sgpPatchUnicodeText sgpPatchUnicodeText_a3
#define sgnRefCount sgnRefCount_fre5
#define sghD2ArchiveData sghD2ArchiveData_k1
#define sghD2ArchivePatch sghD2ArchivePatch_da7l
#define sgbUseLoaded sgbUseLoaded_h1
#define sgnUseLanguage sgnUseLanguage_e1yk

/* FIT: 4 bytes of the DLL differ without this suffix; found by search, the real name is not known */
#define StrGetStringIndexByKey StrGetStringIndexByKey_y

#endif
