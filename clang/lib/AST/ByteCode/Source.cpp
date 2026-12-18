//===--- Source.cpp - Source expression tracking ----------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "Source.h"
#include "clang/AST/Decl.h"
#include "clang/AST/Expr.h"

using namespace clang;
using namespace clang::interp;

QualType ASTSource::getType() const {
  if (const ValueDecl *VD = asValueDecl())
    return VD->getType();
  if (const Expr *E = asExpr())
    return E->getType();
  llvm_unreachable("Shouldn't call this for statements");
}

SourceLocation ASTSource::getLocation() const {
  if (const Expr *E = asExpr())
    return E->getExprLoc();
  if (const Stmt *S = asStmt())
    return S->getBeginLoc();
  if (const Decl *D = asValueDecl())
    return D->getLocation();
  if (const Decl *D = asDecl())
    return D->getBeginLoc();
  return SourceLocation();
}
SourceRange ASTSource::getRange() const {
  if (const Expr *E = asExpr())
    return E->getSourceRange();
  if (const Stmt *S = asStmt())
    return S->getSourceRange();
  if (const Decl *D = asDecl())
    return D->getSourceRange();
  return SourceRange();
}
