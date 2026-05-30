/*execute.c*/

/**
  * @brief Executes nuPython program, given as a Program Graph.
  *
  * MORE INFORMATION?*****
  *
  * @note Nnedi Nwosu
  *
  * @note Starter code: Prof. Joe Hummel
  * @note Northwestern University
  */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>  // true, false
#include <string.h>
#include <assert.h>

#include "programgraph.h"
#include "ram.h"
#include "execute.h"
#include "math.h"


//
// Public functions:
//

/** 
* @brief Return the value of the LHS or RHS pointer
*
* This function returns the value of the left-hand side 
* or right-hand side pointer, and returns false if there 
* is a semantic error (e.g. type error).
*
* @param stmt pointer to the current statment
* @param memory pointer to the memory data structure
* @param expr pointer to the unary expression containing the pointer
* @param expr_value pointer to the value of the unary expression
*
* @return the value of the right-hand/left-hand side expression
**/
static bool retrieve_value(struct STMT* stmt, struct RAM* memory, struct UNARY_EXPR* expr, int* expr_value){

  //check if the value is a string literal
  if (expr->element->element_type == ELEMENT_INT_LITERAL){
    *expr_value = atoi(expr->element->element_value); //retrieve and store value
    return true;
  }

  //check if the value is an identifier
  if (expr->element->element_type == ELEMENT_IDENTIFIER){

    struct RAM_VALUE* value = ram_read_cell_by_name(memory, expr->element->element_value);

    //retrieve and store value
      if (value != NULL){
          *expr_value = value->types.i;
          return true;
      }

  }

  printf("**SEMANTIC ERROR: name '%s' is not defined (line %d)\n", expr->element->element_value, stmt->line);
  return false;
}


/** 
* @brief Return the value of the binary expression
*
* This function performs a mathematical operation between integer 
* literals or identifiers. It returns the value of the binary 
* expression if it executes successfully, and returns false if 
* there is a semantic error (e.g. type error).
*
* @param stmt pointer to the current statment
* @param memory pointer to the memory data structure
* @param rhs_expr pointer to the right-hand side expression of the assignment statement
* @param executed_expr pointer to the value of the executed expression
*
* @return the value of the binary expression
**/
static bool execute_binary_expression(struct STMT* stmt, struct RAM* memory, struct EXPR* rhs_expr, int* executed_expr){

  //intialize pointer values
  int lhs_value = 0;
  int rhs_value = 0;

  struct UNARY_EXPR* lhs = rhs_expr->lhs; //grabs the left hand side of the right-hand expression
  bool success = retrieve_value(stmt, memory, lhs, &lhs_value); //check if the lhs value is valid
  if (!success){
    return false;
  }

  struct UNARY_EXPR* rhs = rhs_expr->rhs; //grabs the right hand side of the right-hand expression
  success = retrieve_value(stmt, memory, rhs, &rhs_value); //check if the rhs value is valid
  if (!success){
    return false;
  }

  //perform the appropriate mathematical operation based on the operator type
  if (rhs_expr->operator_type == OPERATOR_PLUS){
    *executed_expr = lhs_value + rhs_value;
    return true;
  }

  else if (rhs_expr->operator_type == OPERATOR_MINUS){
    *executed_expr = lhs_value - rhs_value;
    return true;
  }

  else if (rhs_expr->operator_type == OPERATOR_ASTERISK){
    *executed_expr = lhs_value * rhs_value;
    return true;
  }

  else if (rhs_expr->operator_type == OPERATOR_POWER){
    *executed_expr = (int)pow(lhs_value, rhs_value);
    return true;
  }

  else if (rhs_expr->operator_type == OPERATOR_MOD){
    if (rhs_value == 0){
      printf("**SEMANTIC ERROR: modulus by 0 (line %d)\n", stmt->line);
      return false;
    }
    else{
      *executed_expr = lhs_value % rhs_value;
      return true;
    }
  }

  else if (rhs_expr->operator_type == OPERATOR_DIV){
    if (rhs_value == 0){
      printf("**SEMANTIC ERROR: division by 0 (line %d)\n", stmt->line);
      return false;
    }
    else{
      *executed_expr = lhs_value / rhs_value;
      return true;
    }
  }

  else{
    printf("**SEMANTIC ERROR: unsupported operator (line %d)\n", stmt->line);
    return false;
  }

  

}


/** 
* @brief Evaluates the right-hand side of an assignment statement. 
*
* This function evaluates the right-hand side of an assignment statement, which may be a binary expression, 
* a unary expression, or a literal. It stores the value of the expression in a RAM_VALUE struct if
* the expression is evaluated successfully, and returns false if there is a semantic error (e.g. type error).
*
* @param stmt pointer to the current statment
* @param memory pointer to the memory data structure
* @param result pointer to the RAM_VALUE taht stores the result
*
* @return true if the expression is evaluated successfully, false if not
**/
static bool evaluate_rhs(struct STMT* stmt, struct RAM* memory, struct RAM_VALUE* result){

  //grab values
  struct EXPR* rhs_expr = stmt->types.assignment->rhs->types.expr; //grabs the right hand side of the assignment statement
  struct UNARY_EXPR* lhs = rhs_expr->lhs; //grabs the left hand side of the right-hand expression
  struct UNARY_EXPR* rhs = rhs_expr->rhs; //grabs the right hand side of the right-hand expression



  //if there is no right hand side, we are done evaluating the expression. store the result.
  if (!rhs_expr->isBinaryExpr){ 


    if (lhs->element->element_type == ELEMENT_INT_LITERAL){ //integer literal
      result->value_type = RAM_TYPE_INT;
      result->types.i = atoi(lhs->element->element_value);
    }

    if (lhs->element->element_type == ELEMENT_REAL_LITERAL){ //real literal
      result->value_type = RAM_TYPE_REAL;
      result->types.d = atof(lhs->element->element_value);
    }

    if (lhs->element->element_type == ELEMENT_STR_LITERAL){ //string literal
      result->value_type = RAM_TYPE_STR;
      result->types.s = lhs->element->element_value;
    }


    if (lhs->element->element_type == ELEMENT_IDENTIFIER){ //identifier

      struct RAM_VALUE* value = ram_read_cell_by_name(memory, lhs->element->element_value);

      if (value == NULL){
        printf("**SEMANTIC ERROR: name '%s' is not defined (line %d)\n", lhs->element->element_value, stmt->line);
        return false;
      }

      //store the result based on the value type
      else {

        result->value_type = value->value_type;

        if (value->value_type == RAM_TYPE_INT){
          result->types.i = value->types.i;
        }

        if (value->value_type == RAM_TYPE_REAL){
          result->types.d = value->types.d;
        }

        if (value->value_type == RAM_TYPE_STR){
          result->types.s = value->types.s;
        }
    }

  }
}

  else{

  //compute the binary expression
  int executed_expr = 0;
  bool sucesss = execute_binary_expression(stmt, memory, rhs_expr, &executed_expr);

  if (!sucesss){
    return false;
  }
  else {
    result->value_type = RAM_TYPE_INT;
    result->types.i = executed_expr;
  }

  }

  return true;

}



/** 
* @brief Return true if the assignment statement executes successfully
*
* This function executes an assignment statement. It returns true 
* if the assignment executes successfully, false if not.
*
* @param stmt pointer to the current statment
* @param memory pointer to the memory data structure
*
* @return true if the current statement executes successfully, false if not (e.g. semantic error)
**/
static bool execute_assignment(struct STMT* stmt, struct RAM* memory){


if (stmt->types.assignment->isPtrDeref){ //pointer dereference assignment

  char* var_name = stmt->types.assignment->var_name;
  struct RAM_VALUE* value = ram_read_cell_by_name(memory, var_name);

  //check if the value exists
  if (value == NULL){
    printf("**SEMANTIC ERROR: name '%s' is not defined (line %d)\n", var_name, stmt->line);
    return false;
  }

  //check if the value is an integer
  if (value->value_type != RAM_TYPE_INT){
    printf("**SEMANTIC ERROR: invalid memory address for pointer assignment (line %d)\n", stmt->line);
    return false;
  } 

  int address = ram_get_addr(memory, var_name);

  struct RAM_VALUE result;
  bool success = evaluate_rhs(stmt, memory, &result); //evaluate the right-hand side of the assignment statement
  if (!success){
    return false;
  }

  success = ram_write_cell_by_addr(memory, result, address);
  if (!success){
    printf("**SEMANTIC ERROR: invalid memory address for pointer assignment (line %d)\n", stmt->line);
    return false;
  }


return true;


}


else{

  struct RAM_VALUE result;
  bool success = evaluate_rhs(stmt, memory, &result); //evaluate the right-hand side of the assignment statement
  if (!success){
    return false;
  }
  
//store the calculated value into memory
  ram_write_cell_by_name(memory, result, stmt->types.assignment->var_name);
  return true;
  }
}


/** 
* @brief Return true if the function call executes successfully
*
* This function executes a function call. It returns true 
* if the function call executes successfully, false if not.
*
* @param stmt pointer to the current statment
* @param memory pointer to the memory data structure
*
* @return true if the current statement executes successfully, false if not (e.g. semantic error)
**/
static bool execute_function_call(struct STMT* stmt, struct RAM* memory){


  //if print() . . .
  if (strcmp(stmt->types.function_call->function_name, "print") == 0 && stmt->types.function_call->parameter == NULL){
    printf("\n");
    return true;

  }

  //if print() with a parameter . . .
  else if (strcmp(stmt->types.function_call->function_name, "print") == 0 && stmt->types.function_call->parameter != NULL){
   
    
    if (stmt->types.function_call->parameter->element_type == ELEMENT_STR_LITERAL){
      printf("%s\n", stmt->types.function_call->parameter->element_value);
      return true;
    }


    else if (stmt->types.function_call->parameter->element_type == ELEMENT_INT_LITERAL){
      printf("%d\n", atoi(stmt->types.function_call->parameter->element_value));
      return true;
    }


    else if (stmt->types.function_call->parameter->element_type == ELEMENT_REAL_LITERAL){
      printf("%lf\n", atof(stmt->types.function_call->parameter->element_value));
      return true;
    }


    else if (stmt->types.function_call->parameter->element_type == ELEMENT_IDENTIFIER){

      struct RAM_VALUE* value = ram_read_cell_by_name(memory, stmt->types.function_call->parameter->element_value);

      if (value == NULL){
        printf("**SEMANTIC ERROR: name '%s' is not defined (line %d)\n", stmt->types.function_call->parameter->element_value, stmt->line);
        return false;
      }

      else {

        if (value->value_type == RAM_TYPE_INT){
          printf("%i\n", value->types.i);
          return true;
        }

        if (value->value_type == RAM_TYPE_REAL){
          printf("%lf\n", value->types.d);
          return true;
        }

        if (value->value_type == RAM_TYPE_STR){
          printf("%s\n", value->types.s);
          return true;
        }

      }
   
    }


    //
  }


  

  //if function_name is anything other than "print", . . . 

    printf("**SEMANTIC ERROR: unknown function (line %d)\n", stmt->line);
    return false;

  

}

/**
  * @brief executes a nuPython program
  *
  * Given a nuPython program graph and a memory, 
  * executes the statements in the program graph.
  * If a semantic error occurs (e.g. type error),
  * an error message is output, execution stops,
  * and the function returns.
  *
  * @param program pointer to first stmt in program graph
  * @param memory pointer to memory unit
  * @return void
  */
void execute(struct STMT* program, struct RAM* memory)
{

  struct STMT* stmt = program;

  //traverse and execute the program statements 
  while (stmt != NULL){ 

    if (stmt->stmt_type == STMT_ASSIGNMENT){  //assignment statement
      //printf("#%d: assignment\n", stmt->line);
      bool result = execute_assignment(stmt, memory);
      if (!result) {
        return;
      }
      stmt = stmt->types.assignment->next_stmt; //advance the pointer
    }

    else if (stmt->stmt_type == STMT_FUNCTION_CALL){ //function call
      //printf("#%d: function call\n", stmt->line);
      bool result = execute_function_call(stmt, memory);
      if (!result) {
        return;
      }
      stmt = stmt->types.function_call->next_stmt; //advance the pointer
    }

    else{
      assert(stmt->stmt_type == STMT_PASS); //pass
      //printf("#%d: pass\n", stmt->line);
      stmt = stmt->types.pass->next_stmt; //advance the pointer
    }
  } //while


 
}
