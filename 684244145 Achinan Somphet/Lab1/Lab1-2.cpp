#include <iostream>
#include <initializer_list>
#include <iomanip>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

bool implies(bool p, bool q) { return !p || q; }

int main() {
    cout << setw(2) << "p" << ' '
         << setw(2) << "q" << ' '
         << setw(2) << "r" << " | "
         << setw(8) << "p AND q" << " | "
         << setw(5) << "NOT r" << " | "
         << setw(16) << "(p AND q) OR NOT r" << " | "
         << setw(11) << "NOT(p OR q)" << " | "
         << setw(12) << "(p AND q)->r" << '\n';

    for (bool p : {true, false})
        for (bool q : {true, false})
            for (bool r : {true, false})
                cout << setw(2) << tf(p) << ' '
                     << setw(2) << tf(q) << ' '
                     << setw(2) << tf(r) << " | "
                     << setw(8) << tf(p && q) << " | "
                     << setw(5) << tf(!r) << " | "
                     << setw(16) << tf((p && q) || !r) << " | "
                     << setw(11) << tf(!(p || q)) << " | "
                     << setw(12) << tf(implies(p && q, r)) << '\n';

    return 0;
}
