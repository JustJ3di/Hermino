//www.elegoo.com
//2016.12.0
#define MEM_SIZE 256


int st[MEM_SIZE];
int sp = 0;
void push(int e){st[sp]= e;sp++;}
int pop(){sp--;return st[sp];}
char istr[20];
int i;


void setup() {
   Serial.begin(9600);
   while(!Serial);
}

void parseInstruction(){
   i= 0;
   while(istr[i]!='\0'){

      int op = 0;
      switch (istr[i]){
         
         case '+':
               push(pop() + pop());
               break;
         case '-':
               op = pop();
               push(pop() - op);
               break;
         case '*':
               push(pop()*pop());
               break;
         case '/':
               op =  pop();
               push(pop()/op);
               break;
         case ' ':
               break;
         default:
               char number[10];
               int j = 0;
               
               while(isdigit(istr[i])){
                  number[j] = istr[i];
                  i++;j++;
               }
               number[j]='\0';
               push(atoi(number));
               break;
         }

      i++;

   }
   
    Serial.print("result: ");

    Serial.println(pop());
}


void loop() {
   
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      istr[i] = '\0';  // fine stringa
      parseInstruction(); //parsing
      i = 0; // reset per la prossima riga
    } else {
      istr[i++] = c;
    }
  }
      

}
