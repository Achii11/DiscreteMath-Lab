#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

bool implies(bool p, bool q) { return !p || q; }

// A truth function of three variables. Unused variables stay unnamed.
using Fn = bool (*)(bool, bool, bool);

int main() {
    bool all = true;
    cout << boolalpha;

    auto verify = [&all](const string& law, Fn lhs, Fn rhs) {
        cout << "\n== " << law << " ==\n";
        cout << "p q r | LHS RHS Equal\n";
        bool ok = true;
        for (bool p : {true, false})
            for (bool q : {true, false})
                for (bool r : {true, false}) {
                    bool a = lhs(p, q, r);
                    bool b = rhs(p, q, r);
                    cout << tf(p) << ' ' << tf(q) << ' ' << tf(r) << " | "
                         << tf(a) << "   " << tf(b) << "   " << (a == b) << '\n';
                    ok = ok && (a == b);
                }
        cout << "Equivalent: " << ok << '\n';
        all = all && ok;
    };

    // Identity laws
    verify("Identity: p AND T = p",
           [](bool p, bool, bool) { return p && true; },
           [](bool p, bool, bool) { return p; });
    verify("Identity: p OR F = p",
           [](bool p, bool, bool) { return p || false; },
           [](bool p, bool, bool) { return p; });

    // Domination laws
    verify("Domination: p OR T = T",
           [](bool p, bool, bool) { return p || true; },
           [](bool, bool, bool) { return true; });
    verify("Domination: p AND F = F",
           [](bool p, bool, bool) { return p && false; },
           [](bool, bool, bool) { return false; });

    // Idempotent laws
    verify("Idempotent: p AND p = p",
           [](bool p, bool, bool) { return p && p; },
           [](bool p, bool, bool) { return p; });
    verify("Idempotent: p OR p = p",
           [](bool p, bool, bool) { return p || p; },
           [](bool p, bool, bool) { return p; });

    // Double negation
    verify("Double negation: NOT NOT p = p",
           [](bool p, bool, bool) { return !(!p); },
           [](bool p, bool, bool) { return p; });

    // Commutative laws
    verify("Commutative: p AND q = q AND p",
           [](bool p, bool q, bool) { return p && q; },
           [](bool p, bool q, bool) { return q && p; });
    verify("Commutative: p OR q = q OR p",
           [](bool p, bool q, bool) { return p || q; },
           [](bool p, bool q, bool) { return q || p; });

    // Associative laws
    verify("Associative: (p AND q) AND r = p AND (q AND r)",
           [](bool p, bool q, bool r) { return (p && q) && r; },
           [](bool p, bool q, bool r) { return p && (q && r); });
    verify("Associative: (p OR q) OR r = p OR (q OR r)",
           [](bool p, bool q, bool r) { return (p || q) || r; },
           [](bool p, bool q, bool r) { return p || (q || r); });

    // Distributive laws
    verify("Distributive: p AND (q OR r) = (p AND q) OR (p AND r)",
           [](bool p, bool q, bool r) { return p && (q || r); },
           [](bool p, bool q, bool r) { return (p && q) || (p && r); });
    verify("Distributive: p OR (q AND r) = (p OR q) AND (p OR r)",
           [](bool p, bool q, bool r) { return p || (q && r); },
           [](bool p, bool q, bool r) { return (p || q) && (p || r); });

    // De Morgan's laws
    verify("De Morgan: NOT(p AND q) = NOT p OR NOT q",
           [](bool p, bool q, bool) { return !(p && q); },
           [](bool p, bool q, bool) { return !p || !q; });
    verify("De Morgan: NOT(p OR q) = NOT p AND NOT q",
           [](bool p, bool q, bool) { return !(p || q); },
           [](bool p, bool q, bool) { return !p && !q; });

    // Absorption laws
    verify("Absorption: p OR (p AND q) = p",
           [](bool p, bool q, bool) { return p || (p && q); },
           [](bool p, bool, bool) { return p; });
    verify("Absorption: p AND (p OR q) = p",
           [](bool p, bool q, bool) { return p && (p || q); },
           [](bool p, bool, bool) { return p; });

    // Negation laws
    verify("Negation: p OR NOT p = T",
           [](bool p, bool, bool) { return p || !p; },
           [](bool, bool, bool) { return true; });
    verify("Negation: p AND NOT p = F",
           [](bool p, bool, bool) { return p && !p; },
           [](bool, bool, bool) { return false; });

    // Implication laws
    verify("Implication: p -> q = NOT p OR q",
           [](bool p, bool q, bool) { return implies(p, q); },
           [](bool p, bool q, bool) { return !p || q; });
    verify("Implication: NOT(p -> q) = p AND NOT q",
           [](bool p, bool q, bool) { return !implies(p, q); },
           [](bool p, bool q, bool) { return p && !q; });

    // Contraposition
    verify("Contraposition: p -> q = NOT q -> NOT p",
           [](bool p, bool q, bool) { return implies(p, q); },
           [](bool p, bool q, bool) { return implies(!q, !p); });

    // Biconditional
    verify("Biconditional: p <-> q = (p -> q) AND (q -> p)",
           [](bool p, bool q, bool) { return p == q; },
           [](bool p, bool q, bool) { return implies(p, q) && implies(q, p); });
    verify("Biconditional: p <-> q = (p AND q) OR (NOT p AND NOT q)",
           [](bool p, bool q, bool) { return p == q; },
           [](bool p, bool q, bool) { return (p && q) || (!p && !q); });

    // XOR
    verify("XOR: p XOR q = (p OR q) AND NOT(p AND q)",
           [](bool p, bool q, bool) { return p != q; },
           [](bool p, bool q, bool) { return (p || q) && !(p && q); });
    verify("XOR: p XOR q = NOT(p <-> q)",
           [](bool p, bool q, bool) { return p != q; },
           [](bool p, bool q, bool) { return !(p == q); });

    cout << "\nAll equivalences verified: " << all << '\n';
    return all ? 0 : 1;
}
