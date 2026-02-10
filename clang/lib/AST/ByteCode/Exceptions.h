//===----------------------- Exceptions.h  ----------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_CLANG_AST_INTERP_EXCEPTIONS_H
#define LLVM_CLANG_AST_INTERP_EXCEPTIONS_H

#include "PrimType.h"
#include "clang/Basic/SourceLocation.h"

// FIXME:
//   1) Since we compile functions anyway, we should record whether they have
//   any kind of throw/catch syntax and mark them nothrow if not.

namespace clang {
class Type;
class ASTContext;
class RecordDecl;

namespace interp {
class Block;

struct TryBlockID final {
  static constexpr uint32_t None = ~0u;
  /// The try block this entry handles exceptions for.
  uint32_t ID;
  /// The enclosing try block, tried when no entry of TryIndex matches.
  uint32_t ParentID;

  TryBlockID(uint32_t ID, uint32_t ParentID) : ID(ID), ParentID(ParentID) {}
};

struct ExceptionTableEntry final {
  TryBlockID TryID;
  unsigned Target;
  /// If CatchType is nullptr, this is a catch-all handler.
  QualType CatchType;
  /// Not a handler: destroys enclosing locals, then re-dispatches the
  /// exception. Matches any type.
  bool IsCleanup = false;

  ExceptionTableEntry(TryBlockID ID, unsigned Target, QualType CatchType,
                      bool IsCleanup = false)
      : TryID(ID), Target(Target), CatchType(CatchType), IsCleanup(IsCleanup) {}

  /// Check if this exception table entry can catch an exception thrown of the
  /// given type.
  bool canCatch(QualType ThrowType, const ASTContext &ASTCtx) const;
};

/// A thrown value.
struct ThrowValue final {
  /// The type of the exception thrown. This is information from the AST and
  /// includes casts.
  QualType Ty;
  /// The allocated memory for the exception object.
  Block *B;
  /// Where the exception was thrown.
  SourceLocation Loc;

  unsigned Handlers = 0;

  /// Base class the active handler catches the exception object (or the
  /// thrown pointer's pointee) as. See getBasePointer().
  const RecordDecl *CastTo = nullptr;
  bool Caught = false;
  bool Rethrown = false;
  bool Thrown = false;

  explicit ThrowValue(QualType Ty, SourceLocation Loc, Block *B)
      : Ty(Ty), B(B), Loc(Loc) {}

  OptPrimType getPrimType() const;
};

llvm::raw_ostream &operator<<(llvm::raw_ostream &OS, const ThrowValue &V);

} // namespace interp
} // namespace clang
#endif
