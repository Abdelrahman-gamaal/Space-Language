#include "vm.h"
#include <iostream>
#include <sstream>

using namespace std;

void VirtualMachine::execute(vector<string> instructions) {

    map<string, int> labels;

    // ================= FIND LABELS =================
    for (int i = 0; i < instructions.size(); i++) {

        stringstream ss(instructions[i]);

        string op;
        ss >> op;

        if (op == "LABEL") {

            string label;
            ss >> label;

            labels[label] = i;
        }
    }

    // instruction pointer
    int ip = 0;

    while (ip < instructions.size()) {

        stringstream ss(instructions[ip]);

        string op;
        ss >> op;

        // ================= PUSH =================
        if (op == "PUSH") {

            int value;
            ss >> value;

            st.push(value);
        }
        // ================= PUSH_STR =================
else if (op == "PUSH_STR") {

    string value;

    getline(ss, value);

    // remove leading space
    if (!value.empty() && value[0] == ' ')
        value.erase(0, 1);

    st.push(value);
}

        // ================= LOAD =================
        else if (op == "LOAD") {

            string name;
            ss >> name;

            st.push(variables[name]);
        }

        // ================= STORE =================
        else if (op == "STORE") {

            string name;
            ss >> name;

            variables[name] = st.top();

            st.pop();
        }

        // ================= ADD =================
        else if (op == "ADD") {

           int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();

            st.push(a + b);
        }

        // ================= SUB =================
        else if (op == "SUB") {

           int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();

            st.push(a - b);
        }

        // ================= MUL =================
        else if (op == "MUL") {

            int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();

            st.push(a * b);
        }

        // ================= DIV =================
        else if (op == "DIV") {

         int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();

            st.push(a / b);
        }
// ================= GT =================
else if (op == "GT") {
int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();
    st.push(a > b);
}

// ================= LT =================
else if (op == "LT") {

int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();
    st.push(a < b);
}

// ================= EQ =================
else if (op == "EQ") {

 int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();

    st.push(a == b);
}

// ================= NEQ =================
else if (op == "NEQ") {

int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();
    st.push(a != b);
}
// ================= GTE =================
else if (op == "GTE") {

 int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();
    st.push(a >= b);
}

// ================= LTE =================
else if (op == "LTE") {

   int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();
    st.push(a <= b);
}
// ================= AND =================
else if (op == "AND") {

   int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();

    st.push(a && b);
}

// ================= OR =================
else if (op == "OR") {

   int b = get<int>(st.top());
st.pop();

int a = get<int>(st.top());
st.pop();

    st.push(a || b);
}
        // ================= PRINT =================
       else if (op == "PRINT") {

    Value value = st.top();

    st.pop();

    cout << "OUTPUT: ";

    if (holds_alternative<int>(value)) {

        cout << get<int>(value);
    }

    else if (holds_alternative<string>(value)) {

        cout << get<string>(value);
    }

    cout << endl;
}

        // ================= INPUT =================
else if (op == "INPUT") {

    string name;
    ss >> name;

    int value;

    cout << "INPUT " << name << ": ";

    cin >> value;

    variables[name] = value;
}
        // ================= JMP_IF_FALSE =================
        else if (op == "JMP_IF_FALSE") {

            string label;
            ss >> label;

           int condition = get<int>(st.top());

            st.pop();

            if (condition == 0) {

                ip = labels[label];

                continue;
            }
        }

        // ================= JMP =================
else if (op == "JMP") {

    string label;
    ss >> label;

    ip = labels[label];

    continue;
}

        // ================= LABEL =================
        else if (op == "LABEL") {

            // nothing
        }

        ip++;
    }
}