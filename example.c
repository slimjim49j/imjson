#include "imjson.c"
#include <stdio.h>

int
main()
{
 enum { BufLn = 10000 };
 char Buf[BufLn] = {0};
 ij_ctx JsonCtx = IJ_CtxNew(Buf, BufLn);
 ij_ctx *C = &JsonCtx;
 
 IJ_Obj(C, "")
 {
  IJ_Num(C, "test", 123);
  IJ_Arr(C, "heyo")
  {
   IJ_Float(C, "", 3.14);
   IJ_Double(C, "", 3.141592653589);
   IJ_SNum(C, "", -100);
   IJ_Null(C, "");
   IJ_Bool(C, "", true);
  }
  IJ_Num(C, "big", UINT64_MAX);
 }
 printf(Buf);

 return 0;
}
