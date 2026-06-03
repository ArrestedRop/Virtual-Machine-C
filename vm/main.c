#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>

//1 METAS
    void goal() {
        char *description = "Implement a simple stack-based virtual machine\n"
                            "in C that can execute a predefined\n" 
                            "set of instructions. The virtual machine \n"
                            "should support basic c arithmetic \n"
                            "operations, control flow, and stack manipulation.\n"
                            "The implementation should include error handling \n"
                            "for common issues such as stack overflow,\n" 
                            "stack underflow, and illegal instructions.";
    }

//2 DATOS
// MACROS
#define ARRAY_LENGHT(arr) (sizeof(arr) / sizeof(arr)[0])
#define VM_STACK_CAPACITY 1024
#define VM_PROGRAM_CAPACITY 1024
#define VM_EXECUTION_LIMIT 64

/// TRAP TYPES DEFINITION
typedef enum {
    TRAP_OK = 0,
    TRAP_STACK_OVERFLOW,
    TRAP_STACK_UNDERFLOW,
    TRAP_ILLEGAL_INST,
    TRAP_ILLEGAL_INST_ACCESS,
    TRAP_ILLEGAL_OPERAND,
    TRAP_DIVISION_BY_ZERO,
} Trap;

// DEBUG FUNCTION TO PRINT THE DETECTED TRAP AS A STRING
const char *trap_to_string(Trap trap) {
    switch(trap) {
        case TRAP_OK :
            return "TRAP_OK";
        case TRAP_STACK_OVERFLOW:
            return "TRAP_STACK_OVERFLOW";
        case TRAP_STACK_UNDERFLOW:
            return "TRAP_STACK_UNDERFLOW";
        case TRAP_ILLEGAL_INST:
            return "TRAP_ILLEGAL_INST";
        case TRAP_ILLEGAL_INST_ACCESS:
            return "TRAP_ILLEGAL_INST_ACCESS";
        case TRAP_ILLEGAL_OPERAND:
            return "TRAP_ILLEGAL_OPERAND";
        case TRAP_DIVISION_BY_ZERO:
            return "TRAP_DIVISION_BY_ZERO"; 
        default: 
            assert(0 && "trap_to_string: Unreacheable");
    }
}

// WORD TYPE
typedef int64_t Word;

// INSTRUCTION TYPERS
typedef enum {
    INST_PUSH,
    INST_DUP,
    INST_PLUS,
    INST_MINUS,
    INST_MULTIPLY,
    INST_DIVIDE,
    INST_JMP,
    INST_JMP_IF,
    INST_EQ,
    INST_HALT,
    INST_PRINT_DEBUG,
}Inst_Type;

// DEBUG FUNCTION, PERMITS TO PRINT THE INSTRUCTION TYPE AS A STRING
const char *inst_type_to_cstrg(Inst_Type type) {
    switch(type) {
            case INST_PUSH:        return "INST_PUSH";
            case INST_DUP:         return "INST_DUP";
            case INST_PLUS:        return "INST_PLUS";
            case INST_MINUS:       return "INST_MINUS";
            case INST_MULTIPLY:    return "INST_MULTIPLY";
            case INST_DIVIDE:      return "INST_DIVIDE";
            case INST_JMP:         return "INST_JMP";
            case INST_JMP_IF:      return "INST_JMP_IF";
            case INST_EQ:          return "INST_EQ";    
            case INST_HALT:        return "INST_HALT";
            case INST_PRINT_DEBUG: return "INST_PRINT_DEBUG";
            default: assert(0 && "inst_type_to_crtrg: Unreachable");
    }
}

// INSTRUCTION STRUCTURE
typedef struct {
    Inst_Type type;
    Word operand;
}Inst;

// VIRTUAL MACHINE STRUCTURE
typedef struct {
    Word stack[VM_STACK_CAPACITY];
    Word stack_size;
    
    Inst program[VM_PROGRAM_CAPACITY];
    Word program_size;

    Word ip;
    int halt;
}Vm;


// INSTRUCTION MACROS
#define MAKE_INST_PUSH(value) {.type = INST_PUSH, .operand = (value)}
#define MAKE_INST_PLUS        {.type = INST_PLUS}
#define MAKE_INST_MINUS       {.type = INST_MINUS}
#define MAKE_INST_MULTIPLY    {.type = INST_MULTIPLY}
#define MAKE_INST_DIVIDE      {.type = INST_DIVIDE}
#define MAKE_INST_JMP(addr)   {.type = INST_JMP, .operand = (addr)}
#define MAKE_INST_DUP(addr)   {.type = INST_DUP, .operand = (addr)}
#define MAKE_INST_HALT        {.type = INST_HALT, .operand = (address)}

//3 PROCESOS
// INSTRUCTION EXECUTOR
Trap vm_executable_inst(Vm *vm) 
{
    if (vm->ip < 0 || vm->ip >= vm->program_size) 
        return TRAP_ILLEGAL_INST_ACCESS;

    Inst inst = vm->program[vm->ip];

    switch(inst.type) {

        case INST_PUSH: 
            if(vm->stack_size >= VM_STACK_CAPACITY) return TRAP_STACK_OVERFLOW;
            vm->stack[vm->stack_size++] = inst.operand;
            vm->ip += 1;
        break;

        case INST_PLUS:
            if (vm->stack_size < 2) return TRAP_STACK_UNDERFLOW;
            vm->stack[vm->stack_size - 2] += vm->stack[vm->stack_size - 1];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        case INST_MINUS:
            if(vm->stack_size < 2) return TRAP_STACK_OVERFLOW;
            vm->stack[vm->stack_size - 2] -= vm->stack[vm->stack_size - 1];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        case INST_MULTIPLY:
            if(vm->stack_size < 2) return TRAP_STACK_OVERFLOW;
            vm->stack[vm->stack_size - 2] *= vm->stack[vm->stack_size - 1];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        case INST_DIVIDE:
            if(vm->stack[vm->stack_size - 1] == 0) return TRAP_DIVISION_BY_ZERO;
            if(vm->stack_size < 2) return TRAP_STACK_OVERFLOW;
            vm->stack[vm->stack_size - 2] /= vm->stack[vm->stack_size - 1];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        case INST_JMP:  vm->ip = inst.operand; break;
        
        case INST_JMP_IF:
            if (vm->stack_size < 2) return TRAP_STACK_UNDERFLOW;
            if (vm->stack[vm->stack_size - 1]) {
                vm->stack_size -= 1;
                vm->ip = inst.operand;
            } else {
             vm->ip += 1;
            }
        break;

        case INST_HALT: vm->halt = 1; break;

        case INST_EQ:
            if (vm->stack_size < 2) return TRAP_STACK_UNDERFLOW;
            vm->stack[vm->stack_size - 2] = vm->stack[vm->stack_size - 1] == vm->stack[vm->stack_size-2];
            vm->stack_size -= 1;
            vm->ip += 1;
        break;

        case INST_PRINT_DEBUG:
            if (vm->stack_size < 1) return TRAP_STACK_UNDERFLOW;
            printf("%lld", vm->stack[vm->stack_size - 1]);
            vm->stack_size -= 1;
            vm->ip += 1;
            break;

        case INST_DUP:
            if (vm->stack_size >= VM_STACK_CAPACITY) return TRAP_STACK_OVERFLOW;
            if (vm->stack_size - inst.operand <= 0) return TRAP_STACK_UNDERFLOW;
            if (inst.operand < 0) return TRAP_ILLEGAL_OPERAND;

            vm->stack[vm->stack_size] = vm->stack[vm->stack_size - 1 - inst.operand];
            vm->stack_size += 1;
            vm->ip += 1;
            break;

        default: 
            return TRAP_ILLEGAL_INST;
    }
    return TRAP_OK;
}


// PROGRAM LOADER
void vm_load_program_from_memory(Vm *vm, Inst *program, size_t program_size)
{
    assert(program_size < VM_PROGRAM_CAPACITY);
    memcpy(vm->program, program, sizeof(program[0]) * program_size);
    vm->program_size = program_size;
    
}

// 4 SALIDA
// DEBUG FUNCTION (PRINTS THE CONTENT OF THE STACK)
void vm_dump_stack(FILE *stream, const Vm *vm) {
    fprintf(stream, "Stack:\n");
    if(vm->stack_size >0) {
        for(size_t i = 0; i < vm->stack_size; i++) {
            fprintf(stream, " %lld\n", vm->stack[i]);
        }
    }   else {
        fprintf(stream, " <empty>\n");
    }
}
// PROGRAM TESTER
Vm vm = {0};
Inst program[] = {
    MAKE_INST_PUSH(0),      // 0
    MAKE_INST_PUSH(1),      // 1
    MAKE_INST_DUP(1),       // 2
    MAKE_INST_DUP(1),       // 3
    MAKE_INST_PLUS,         // 4
    MAKE_INST_JMP(2),       // 5
};

//5 NAVEGACION
// MAIN
int main()
{   
    goal();
    vm_load_program_from_memory(&vm, program, ARRAY_LENGHT(program));
    for (int i = 0;  i < 69 && !vm.halt; i++) {
        Trap trap = vm_executable_inst(&vm);
        vm_dump_stack(stdout, &vm);
        if(trap != TRAP_OK) {
            fprintf(stderr, "Error detected, Trap activated: %s\n", trap_to_string(trap));
            exit(1);
        }
    }
    vm_dump_stack(stdout, &vm);

    return 0;
}