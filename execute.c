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
* @brief Return true if the current statement executes successfully
*
* This function executes a function call statement. It returns true 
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
    printf("%s\n", stmt->types.function_call->parameter->element_value);
    return true;
  }

  //if function_name is anything other than "print", . . . 
  else {
    printf("**SEMANTIC ERROR: unknown function (line %d)\n", stmt->line);
    return false;

  }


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

  //traverse through the program statements
  while (stmt != NULL){ 

    if (stmt->stmt_type == STMT_ASSIGNMENT){  //assignment statement
      //printf("#%d: assignment\n", stmt->line);
      stmt = stmt->types.assignment->next_stmt; //advance the pointer
    }

    else if (stmt->stmt_type == STMT_FUNCTION_CALL){  //function call
      //printf("#%d: function call\n", stmt->line);
      bool result = execute_function_call(stmt, memory);
      if (!result) {
        return;
      }
      stmt = stmt->types.function_call->next_stmt; //advance the pointer
    }

    else{
      assert(stmt->stmt_type == STMT_PASS);  //pass
      //printf("#%d: pass\n", stmt->line);
      stmt = stmt->types.pass->next_stmt; //advance the pointer
    }
  } //while


 
}
