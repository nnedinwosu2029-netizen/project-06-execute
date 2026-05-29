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


//
// Public functions:
//


/** 
* @brief Return true if the assignment statement executes successfully
*
* This function executes an assignment statement. It returns true 
* if the assignment executes successfully, false if not.
*
* @param stmt pointer to the current statment
* @param memory pointer to the memory data structure
* @return true if the current statement executes successfully, false if not (e.g. semantic error)
**/
static bool execute_assignment(struct STMT* stmt, struct RAM* memory){


  //grab values
  struct EXPR* rhs_expr = stmt->types.assignment->rhs->types.expr; //grabs the right hand side of the assignment statement
  struct UNARY_EXPR* lhs = rhs_expr->lhs; //grabs the left hand side of the right-hand expression
  struct UNARY_EXPR* rhs = rhs_expr->rhs; //grabs the right hand side of the right-hand expression


  struct RAM_VALUE result;


  //if there is no right hand side, we are done evaluating the expression
  if (!rhs_expr->isBinaryExpr){ 

    if (lhs->element->element_type == ELEMENT_INT_LITERAL){
      result.value_type = RAM_TYPE_INT;
      result.types.i = atoi(lhs->element->element_value);;
    }

    if (lhs->element->element_type == ELEMENT_REAL_LITERAL){
      result.value_type = RAM_TYPE_REAL;
      result.types.d = atof(lhs->element->element_value);
    }

    if (lhs->element->element_type == ELEMENT_STR_LITERAL){
      result.value_type = RAM_TYPE_STR;
      result.types.s = lhs->element->element_value;
    }


    if (lhs->element->element_type == ELEMENT_IDENTIFIER){

      struct RAM_VALUE* value = ram_read_cell_by_name(memory, lhs->element->element_value);

      if (value == NULL){
        printf("**SEMANTIC ERROR: name '%s' is not defined (line %d)\n", lhs->element->element_value, stmt->line);
        return false;
      }

      else {

        result.value_type = value->value_type;

        if (value->value_type == RAM_TYPE_INT){
          result.types.i = value->types.i;
        }

        if (value->value_type == RAM_TYPE_REAL){
          result.types.d = value->types.d;
        }

        if (value->value_type == RAM_TYPE_STR){
          result.types.s = value->types.s;
        }

      
    }

  }

  //else{





/*
    //convert string literals into integrer vlaues
    if (rhs->element->element_type == ELEMENT_INT_LITERAL){
      int rhs_value = atoi(rhs->element->element_value);
    }

    if (lhs->element->element_type == ELEMENT_INT_LITERAL){
      int lhs_value = atoi(lhs->element->element_value);
    }


    
    //execute expressions
    if (rhs_expr->operator_type == OPERATOR_PLUS){
      int executed_expr = lhs_value + rhs_value;
    }

    else if (rhs_expr->operator_type == OPERATOR_MINUS){
      int executed_expr = lhs_value - rhs_value;
    }

    else if (rhs_expr->operator_type == OPERATOR_ASTERISK){
      int executed_expr = lhs_value * rhs_value;
    }

    else if (rhs_expr->operator_type == OPERATOR_DIV){
      int executed_expr = lhs_value / rhs_value;
    }

    else{
      printf("**SEMANTIC ERROR: unsupported operator (line %d)\n", stmt->line);
      return false;
    }

  
*/



  }



//store the calculated value into memory

  ram_write_cell_by_name(memory, result, stmt->types.assignment->var_name);

  return true;
}


/** 
* @brief Return true if the function call executes successfully
*
* This function executes a function call. It returns true 
* if the function call executes successfully, false if not.
*
* @param stmt pointer to the current statment
* @param memory pointer to the memory data structure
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
