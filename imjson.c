#pragma once
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#if __has_include("itoa_yy.c")
#include "itoa_yy.c"
#define IJ_YY 1
#endif
#if __has_include("zmij.c")
#include "zmij.c"
#define IJ_ZMIJ 1
#endif

#define IJ_Min(A, B) (((A) < (B)) ? (A) : (B))
#define IJ_Max(A, B) (((A) > (B)) ? (A) : (B))
#define IJ_DeferLoop(Begin, End) for (int _I_ = ((Begin), 0); !_I_; _I_ += 1, (End))

typedef struct ij_ctx ij_ctx;
struct ij_ctx
{
 char *P;
 size_t Ln;
 size_t ElWritten;
};

static ij_ctx
IJ_CtxNew(char *P, size_t Ln)
{
 return (ij_ctx){ .P = P, .Ln = Ln, };
}

static void
IJ_StrFromDbl(ij_ctx *C, double N)
{
#if IJ_ZMIJ
 if (C->Ln >= zmij_double_buffer_size)
 {
  size_t WriteLn = zmij_detail_write_double(N, C->P) - C->P;
  C->P += WriteLn;
  C->Ln -= WriteLn;
 }
#else
// todo use printf or dtoa or something
#error No dtoa impl found
#endif
}

static void
IJ_StrFromFlt(ij_ctx *C, float N)
{
#if IJ_ZMIJ
 if (C->Ln >= zmij_float_buffer_size)
 {
  size_t WriteLn = zmij_detail_write_float(N, C->P) - C->P;
  C->P += WriteLn;
  C->Ln -= WriteLn;
 }
#else
// todo use printf or dtoa or something
#error No dtoa impl found
#endif
}

static void
IJ_StrFromU64(ij_ctx *C, size_t N)
{
#if IJ_YY
if (C->Ln >= 20)
{
 size_t WriteLn = itoa_u64_yy(N, C->P) - C->P;
 C->P += WriteLn;
 C->Ln -= WriteLn;
}

#else
 enum { BufLen = 32 };
 char Buf[BufLen] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0x30};
 char Digits = 0;
 for (; N > 0; N /= 10)
 {
  Buf[BufLen - ++Digits] = N % 10 + 0x30;
 }
 Digits = IJ_Max(1, Digits);

 if (C->Ln >= Digits)
 {
  memcpy(C->P, Buf + BufLen - Digits, Digits);
  C->P += Digits;
  C->Ln -= Digits;
 }
#endif
}

static void
IJ_WriteArr(ij_ctx *C, char *Str, size_t Ln)
{
 size_t WriteLn = IJ_Min(C->Ln, Ln);
 memcpy(C->P, Str, WriteLn);
 C->Ln -= WriteLn;
 C->P += WriteLn;
}

static void
IJ_WriteStr(ij_ctx *C, char *CStr)
{
 IJ_WriteArr(C, CStr, strlen(CStr));
}

static void
IJ_Comma(ij_ctx *C)
{
 if (1 & C->ElWritten)
 {
  IJ_WriteStr(C, ",");
 }
 C->ElWritten |= 1;
}

static void
IJ_Key(ij_ctx *C, char *Key)
{
 IJ_Comma(C);
 if (strlen(Key))
 {
  IJ_WriteStr(C, "\"");
  IJ_WriteStr(C, Key);
  IJ_WriteStr(C, "\":");
 }
}

static void
IJ_Open(ij_ctx *C, char *Key, char *Str)
{
 IJ_Key(C, Key);
 C->ElWritten <<= 1;
 IJ_WriteStr(C, Str);
}

static void
IJ_Close(ij_ctx *C, char *Str)
{
 C->ElWritten >>= 1;
 IJ_WriteStr(C, Str);
}

static void
IJ_Str(ij_ctx *C, char *Key, char *Val)
{
 IJ_Key(C, Key);
 IJ_WriteStr(C, "\"");
 IJ_WriteStr(C, Val);
 IJ_WriteStr(C, "\"");
}

static void
IJ_Num(ij_ctx *C, char *Key, size_t Val)
{
 IJ_Key(C, Key);
 IJ_StrFromU64(C, Val);
}

static void
IJ_SNum(ij_ctx *C, char *Key, intptr_t Val)
{
 IJ_Key(C, Key);
 if (Val < 0)
 {
  IJ_WriteStr(C, "-");
  Val *= -1;
 }
 IJ_StrFromU64(C, Val);
}

static void
IJ_Float(ij_ctx *C, char *Key, float Val)
{
 IJ_Key(C, Key);
 IJ_StrFromFlt(C, Val);
}

static void
IJ_Double(ij_ctx *C, char *Key, double Val)
{
 IJ_Key(C, Key);
 IJ_StrFromDbl(C, Val);
}

static void
IJ_Bool(ij_ctx *C, char *Key, bool Val)
{
 IJ_Key(C, Key);
 IJ_WriteStr(C, Val ? "true" : "false");
}

static void
IJ_Null(ij_ctx *C, char *Key)
{
 IJ_Key(C, Key);
 IJ_WriteStr(C, "null");
}

#define IJ_Obj(Ctx, Key) IJ_DeferLoop(IJ_Open((Ctx), (Key), "{"), IJ_Close((Ctx), "}"))
#define IJ_Arr(Ctx, Key) IJ_DeferLoop(IJ_Open((Ctx), (Key), "["), IJ_Close((Ctx), "]"))
