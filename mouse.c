#include <stdio.h>
#include <string.h>
#include<ctype.h>
#include <stdlib.h>


#define STACK_SIZE 64
#define PROG_SIZE 128
#define ADDRESS_SIZE 26
#define ADDRESS_OFFSET 65 //it equal to 'A' in ASCII 


#define OK 0 
#define DIV_ZERO 1
#define OUT_OF_MEMORY 2
#define STRING_ERROR 3


//virtual machine
typedef struct mouse{

    int stack[STACK_SIZE],pc,sp,address[ADDRESS_SIZE],pointer_address:5;//bitfiels only 32 number

}VMouse;

//init vm

void init(VMouse *vm){
    vm->pc = 0;
    vm->sp = 0;
    vm->pointer_address = 0;
    memset(vm->stack,0,STACK_SIZE);
    memset(vm->address,0,ADDRESS_SIZE);
}


//push value to stack
void push(VMouse *vm,int operand){

    if(vm->sp >= STACK_SIZE)
        exit(OUT_OF_MEMORY);
    vm->stack[++vm->sp] = operand;
}


//pop value from stack
int pop(VMouse *vm){
    if(vm->sp <= 0){
        exit(OUT_OF_MEMORY);
    }
    return vm->stack[vm->sp--];
}

//store variable
int store(VMouse *vm){
    int ret = pop(vm);
    if(ret == OUT_OF_MEMORY)
        exit(OUT_OF_MEMORY);
    vm->address[vm->pointer_address] = ret;
    return OK;
}

//recall variable
int recall(VMouse *vm){
       
        push(vm, vm->address[vm->pointer_address]);

        return OK;
}


//set the pointer_address
int set_address(VMouse *vm, char address){
    //implicit casting char to int
    vm->pointer_address = address-ADDRESS_OFFSET;
}


int runtime(VMouse *vm, char prog[],int size){

    int op;

    while(vm->pc<size){
        prog[vm->pc];
       
        if (isdigit(prog[vm->pc])) {
            int number = 0;
            while (vm->pc < size && isdigit(prog[vm->pc])) {
                number = number * 10 + (prog[vm->pc] - '0');
                vm->pc++;
            }
            push(vm,number);
            continue; 
        }else if (prog[vm->pc] == '\"') {
            vm->pc++; // Consume the opening quote (")
            
            while (vm->pc < size && prog[vm->pc] != '\"') 
            {
                char char_to_print = prog[vm->pc];
                
                if (char_to_print == '!') {
                    putchar('\n');
                } else {
                    putchar(char_to_print);
                }
                
                vm->pc++;
            }
        
            if (vm->pc < size && prog[vm->pc] == '\"') {
                vm->pc++; 
            } else {
                fprintf(stderr, "\nERRORE: Stringa aperta non chiusa.\n");
                exit(STRING_ERROR);
            }
        }
        switch (prog[vm->pc])
        {
           
            case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G':
            case 'H': case 'I': case 'J': case 'K': case 'L': case 'M': case 'N':
            case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T': case 'U':
            case 'V': case 'W': case 'X': case 'Y': case 'Z':
            set_address(vm,prog[vm->pc]);
            break;
        case '+':
            push(vm,pop(vm)+pop(vm));
            break;
        case '-':
            op = pop(vm);
            vm->stack[vm->sp] = pop(vm) - op;
            break;
        case '*':
            vm->stack[vm->sp] = pop(vm)*pop(vm);
            break;
        case '/':
            op = pop(vm);
            if(op == 0){printf("Divided by zero is not legal!");return DIV_ZERO;}
            vm->stack[vm->sp] = pop(vm) / op;
            break;
        case '!':
            printf("%d\n",vm->stack[vm->sp]);
            break;
        case '.':
            recall(vm);
            break;
        case ':':
            store(vm);
            break;
        case '<':
            op = pop(vm);
            push(vm,(op < pop(vm)));
            break;
        case '=':
            push(vm,(op == pop(vm)));
            break;
        case '>':
            push(vm,(op > pop(vm)));
            break;
        case '$':
            return 0;
            
        }
        vm->pc++;
    }
    return OK;
}

int main(int argc, char const *argv[])
{
    char prog[] = "4 A:\
                    A. !";
    VMouse vm;
    init(&vm);

    runtime(&vm,prog,strlen(prog));
    return 0;
}
