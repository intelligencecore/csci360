// ============================================================================
//  CSCI 360 - Project 1, Part 1
//  Substitution-Cipher Cryptanalysis by Frequency Analysis
//
//  This program:
//    1. Stores the given ciphertext.
//    2. Counts every letter A-Z and prints its relative frequency (%).
//    3. Prints the standard English letter frequencies (Table 1.1) alongside,
//       sorted so the two columns can be compared directly.
//    4. Applies the substitution key that was recovered by matching the
//       high-frequency cipher letters to the high-frequency English letters
//       and then refining the guesses until the text became readable.
//    5. Prints the fully decrypted plaintext.
//
//  Build:  g++ -std=c++17 -O2 frequency_analysis.cpp -o frequency_analysis
//  Run:    ./frequency_analysis
// ============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cctype>

using namespace std;

int main() {
    // ---- The ciphertext (as provided in the assignment) --------------------
    string ciphertext =
        "lrvmnir bpr sumvbwvr jx bpr lmiwv yjeryrkbi jx qmbm wi "
        "bpr xjvni mkd ymibrut jx irhx wi bpr riirkvr jx "
        "ymbinlmtmipw utn qmumbr dj w ipmhh but bj rhnvwdmbr bpr "
        "yjeryrkbi jx bpr qmbm mvvjudwko bj yt wkbrusurbmbwjk "
        "lmird jk xjubt trmui jx ibndt "
        "wb wi kjb mk rmit bmiq bj rashmwk rmvp yjeryrkb mkd wbi "
        "iwokwxwvmkvr mkd ijyr ynib urymwk nkrashmwkrd bj ower m "
        "vjyshrbr rashmkmbwjk jkr cjnhd pmer bj lr fnmhwxwrd mkd "
        "wkiswurd bj invp mk rabrkb bpmb pr vjnhd urmvp bpr ibmbr "
        "jx rkhwopbrkrd ywkd vmsmlhr jx urvjokwgwko ijnkdhrii "
        "ijnkd mkd ipmsrhrii ipmsr w dj kjb drry ytirhx bpr xwkmh "
        "mnbpjuwbt lnb yt rasruwrkvr cwbp qmbm pmi hrxb kj djnlb "
        "bpmb bpr xjhhjcwko wi bpr sujsru msshwvmbwjk mkd "
        "wkbrusurbmbwjk w jxxru yt bprjuwri wk bpr pjsr bpmb bpr "
        "riirkvr jx jqwkmcmk qmumbr cwhh urymwk wkbmvb";

    // ---- Standard English relative frequencies (Table 1.1) -----------------
    // Index 0 = 'A' ... 25 = 'Z'
    double english[26] = {
        0.0817, 0.0150, 0.0278, 0.0425, 0.1270, 0.0223, 0.0202, 0.0609,
        0.0697, 0.0015, 0.0077, 0.0403, 0.0241, 0.0675, 0.0751, 0.0193,
        0.0010, 0.0599, 0.0633, 0.0906, 0.0276, 0.0098, 0.0236, 0.0015,
        0.0197, 0.0007
    };

    // ---- Step 1: count letters --------------------------------------------
    long count[26] = {0};
    long total = 0;
    for (char c : ciphertext) {
        if (isalpha(static_cast<unsigned char>(c))) {
            count[tolower(c) - 'a']++;
            total++;
        }
    }

    // ---- Step 2: print the frequency comparison, sorted high -> low --------
    // Build an index list and sort by cipher frequency (descending).
    vector<int> order(26);
    for (int i = 0; i < 26; ++i) order[i] = i;
    sort(order.begin(), order.end(),
         [&](int a, int b) { return count[a] > count[b]; });

    cout << "Total letters analysed: " << total << "\n\n";
    cout << "Cipher letter frequencies (sorted) vs. English (Table 1.1):\n";
    cout << "-------------------------------------------------------------\n";
    cout << "  Cipher   Count   Cipher%      Closest-rank English letter\n";
    cout << "-------------------------------------------------------------\n";

    // For the right-hand column, also rank the English letters high -> low.
    vector<int> engOrder(26);
    for (int i = 0; i < 26; ++i) engOrder[i] = i;
    sort(engOrder.begin(), engOrder.end(),
         [&](int a, int b) { return english[a] > english[b]; });

    cout << fixed << setprecision(2);
    for (int r = 0; r < 26; ++r) {
        int ci = order[r];
        double freq = total ? (100.0 * count[ci] / total) : 0.0;
        char engLetter = char('A' + engOrder[r]);
        double engPct = english[engOrder[r]] * 100.0;
        cout << "     " << char('A' + ci)
             << "     " << setw(5) << count[ci]
             << "    " << setw(6) << freq << "%"
             << "        " << engLetter
             << " (" << setw(5) << engPct << "%)\n";
    }
    cout << "-------------------------------------------------------------\n\n";

    // ---- Step 3: the recovered substitution key ---------------------------
    // key[cipherLetter] = plaintextLetter  (both lowercase)
    // Recovered by matching frequencies and iteratively refining until the
    // text read as English. 'z' never appears in the ciphertext.
    string key(26, '?');
    key['l' - 'a'] = 'b'; key['r' - 'a'] = 'e'; key['v' - 'a'] = 'c';
    key['m' - 'a'] = 'a'; key['n' - 'a'] = 'u'; key['i' - 'a'] = 's';
    key['b' - 'a'] = 't'; key['p' - 'a'] = 'h'; key['s' - 'a'] = 'p';
    key['u' - 'a'] = 'r'; key['w' - 'a'] = 'i'; key['j' - 'a'] = 'o';
    key['x' - 'a'] = 'f'; key['y' - 'a'] = 'm'; key['e' - 'a'] = 'v';
    key['k' - 'a'] = 'n'; key['q' - 'a'] = 'k'; key['d' - 'a'] = 'd';
    key['t' - 'a'] = 'y'; key['h' - 'a'] = 'l'; key['o' - 'a'] = 'g';
    key['c' - 'a'] = 'w'; key['f' - 'a'] = 'q'; key['g' - 'a'] = 'z';
    key['a' - 'a'] = 'x';

    // ---- Step 4: decrypt ---------------------------------------------------
    string plaintext;
    plaintext.reserve(ciphertext.size());
    for (char c : ciphertext) {
        if (isalpha(static_cast<unsigned char>(c))) {
            char p = key[tolower(c) - 'a'];
            plaintext += p;
        } else {
            plaintext += c;   // keep spaces
        }
    }

    cout << "Recovered substitution key (cipher -> plain):\n";
    for (int i = 0; i < 26; ++i)
        cout << char('A' + i) << "->" << char(toupper(key[i])) << "  ";
    cout << "\n\n";

    cout << "Decrypted plaintext:\n";
    cout << "-------------------------------------------------------------\n";
    cout << plaintext << "\n";
    cout << "-------------------------------------------------------------\n";

    return 0;
}
