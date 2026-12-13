#ifndef EXPR_TYPE_CHECK_HPP
#define EXPR_TYPE_CHECK_HPP

#include "expr.hpp"

class TypeCheckVisitor;

namespace {

bool isNumeric(ExprType type) {
  return type == ExprType::Integer || type == ExprType::Float;
}

bool isValueType(ExprType type) {
  return isNumeric(type) || type == ExprType::Boolean;
}

ExprType arithmeticResult(ExprType left, ExprType right) {
  if (left == ExprType::Integer && right == ExprType::Integer) {
    return ExprType::Integer;
  }
  return ExprType::Float;
}

} // namespace

class TypeCheckVisitor : public ExprNodeVisitor {
public:
  void visit(Variable &) override {}

  void visit(IntegerConstant &) override {}

  void visit(FloatConstant &) override {}

  void visit(BooleanConstant &) override {}

  void visit(UnaryArithOp &node) override {
    node.getOperand().accept(*this);
    ExprType operand = node.getOperand().getType();
    node.setType(isNumeric(operand) ? operand : ExprType::ErrorType);
  }

  void visit(LogicalNotOp &node) override {
    node.getOperand().accept(*this);
    ExprType operand = node.getOperand().getType();
    node.setType(operand == ExprType::Boolean ? ExprType::Boolean
                                              : ExprType::ErrorType);
  }

  void visit(BinaryArithOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    ExprType left = node.getLHS().getType();
    ExprType right = node.getRHS().getType();
    node.setType(isNumeric(left) && isNumeric(right)
                     ? arithmeticResult(left, right)
                     : ExprType::ErrorType);
  }

  void visit(RelationalOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    ExprType left = node.getLHS().getType();
    ExprType right = node.getRHS().getType();
    node.setType(isNumeric(left) && isNumeric(right) ? ExprType::Boolean
                                                     : ExprType::ErrorType);
  }

  void visit(EqualityOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    ExprType left = node.getLHS().getType();
    ExprType right = node.getRHS().getType();
    bool compatible = isValueType(left) && isValueType(right) &&
                      (left == right || (isNumeric(left) && isNumeric(right)));
    node.setType(compatible ? ExprType::Boolean : ExprType::ErrorType);
  }

  void visit(BinaryLogicalOp &node) override {
    node.getLHS().accept(*this);
    node.getRHS().accept(*this);
    ExprType left = node.getLHS().getType();
    ExprType right = node.getRHS().getType();
    node.setType(left == ExprType::Boolean && right == ExprType::Boolean
                     ? ExprType::Boolean
                     : ExprType::ErrorType);
  }

  void visit(ConditionalOp &node) override {
    node.getCondition().accept(*this);
    node.getExprTrue().accept(*this);
    node.getExprFalse().accept(*this);
    ExprType condition = node.getCondition().getType();
    ExprType exprTrue = node.getExprTrue().getType();
    ExprType exprFalse = node.getExprFalse().getType();
    ExprType result = ExprType::ErrorType;
    if (condition == ExprType::Boolean && isValueType(exprTrue) &&
        isValueType(exprFalse)) {
      if (exprTrue == exprFalse) {
        result = exprTrue;
      } else if (isNumeric(exprTrue) && isNumeric(exprFalse)) {
        result = ExprType::Float;
      }
    }
    node.setType(result);
  }
};

void typeCheck(Expr &expr) {
  TypeCheckVisitor visitor;
  expr.accept(visitor);
}

#endif // EXPR_TYPE_CHECK_HPP
