#include <stack>

#include <iostream>



#define MAX 1024



struct Context {
    char tokens[MAX][MAX];
    unsigned int size = 0;
};



void tokenize(const char line[MAX], Context* context) {
    unsigned int cntr = 0;

    for (unsigned int i = 0; line[i] != '\0'; ++i) {
        if (line[i] != ' ') {
            context->tokens[context->size][cntr] = line[i];

            cntr = cntr + 1;
        } else {
            if (i > 0 && line[i - 1] == ' ') {
                continue;
            } else {
                context->tokens[context->size][cntr] = '\0';

                context->size   = context->size + 1 ;
                cntr            = 0                 ;
            }
        }
    }

    if (cntr > 0) {
        context->tokens[context->size][cntr] = '\0';

        context->size = context->size + 1;
    }
}

void printContext(Context* context) {
    std::cout << "The number of tokens are: " << context->size << std::endl;

    std::cout << "The tokens are: " << std::endl;

    for (unsigned int i = 0; i < context->size; ++i) {
        std::cout << "Token is: " << context->tokens[i] << std::endl;
    }
}



bool isOperation(const char token[MAX]) {
    if (token[0] == '\0') {
        return false;
    }

    if (token[1] != '\0') {
        return false;
    }

    return
        token[0]    ==  '+' ||
        token[0]    ==  '-' ||
        token[0]    ==  '*' ||
        token[0]    ==  '/';
}

bool isNumber(const char token[MAX]) {
    if (token[0] == '\0') {
        return false;
    }

    for (unsigned int i = 0; token[i] != '\0'; ++i) {
        if (std::isdigit(token[i]) == false) {
            return false;
        }
    }

    return true;
}



int convertToNumber(const char token[MAX]) {
    if (isNumber(token) == false) {
        throw std::logic_error("Logic Error!");
    }

    int             result  =   0;
    unsigned int    index   =   0;

    while (token[index] != '\0') {
        int d = (token[index] - '0');
        result = result * 10 + d    ;

        index = index + 1;
    }

    return result;
}



int applyOperation(char operation, int number1, int number2) {
    switch (operation) {
        case '+':   return number1 + number2;
        case '-':   return number1 - number2;
        case '*':   return number1 * number2;
        case '/':   return number1 / number2;   // Check for 0...
    }

    return 0;
}

int getPrecedence(char operation) {
    switch (operation) {
        case '+':   case '-':   return 1;
        case '*':   case '/':   return 2;
    }

    return 0;
}


int main() {
    char line[MAX] = { 0 };

    std::cout << "Enter the Expression: " << std::endl;

    std::cin.getline(line, MAX);

    Context context;

    tokenize(line, &context);

    printContext(&context);



    std::stack<int  >   nums;
    std::stack<char >   oprs;


    // При валиден израз...

    for (unsigned int i = 0; i < context.size; ++i) {
        if (isOperation(context.tokens[i])) {
            // Ако срещнем операция, изпълняваме всички операции, които са били
            // в стека с операции, с приоритет по-голям оп приоритета на текуща
            // операция, която се разглежда в момента. След това добавяме и нея.

            while (oprs.empty() == false && getPrecedence(oprs.top()) > getPrecedence(context.tokens[i][0])) {
                int number2 = nums.top();   nums.pop();
                int number1 = nums.top();   nums.pop();

                char operation = oprs.top();    oprs.pop();

                nums.push(applyOperation(operation, number1, number2));
            }

            oprs.push(context.tokens[i][0]);
        } else {
            // Тук е разликата с RPN. Когато имаме число, проверяваме
            // дали има някакви операции в стека и ги изпълняваме при
            // възможност, т.е. докато има изобщо някакви операции.
            // Накрая поставяме числото в стека с операнди.

            while (oprs.empty() == false) {
                int number2 = nums.top();   nums.pop();
                int number1 = nums.top();   nums.pop();

                char operation = oprs.top();    oprs.pop();

                nums.push(applyOperation(operation, number1, number2));
            }

            nums.push(convertToNumber(context.tokens[i]));
        }
    }

    // След обхождане на низа не забравяме да
    // изпълним всички операции, които не са
    // били изпълнявани досега от стека ни с
    // операции...

    while (oprs.empty() == false) {
        int number2 = nums.top();   nums.pop();
        int number1 = nums.top();   nums.pop();

        char operation = oprs.top();    oprs.pop();

        nums.push(applyOperation(operation, number1, number2));
    }

    std::cout << "The result is: " << nums.top() << std::endl;


    return 0;
}
