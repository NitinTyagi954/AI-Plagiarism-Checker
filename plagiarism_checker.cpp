#include <bits/stdc++.h>
using namespace std;

// ANSI Color codes
#define COLOR_BOTH "\033[1;37;45m"
#define COLOR_CONT "\033[1;37;46m"
#define COLOR_LCS "\033[1;30;43m"
#define COLOR_RESET "\033[0m"

string cleanText(const string& s) {
    string out;
    for (char ch : s) {
        if (isalnum((unsigned char)ch) || isspace((unsigned char)ch)) {
            out.push_back((char)tolower((unsigned char)ch));
        } else {
            out.push_back(' ');
        }
    }
    return out;
}

vector<string> tokenize(const string& s) {
    vector<string> tokens;
    string word;
    for (char ch : s) {
        if (isspace((unsigned char)ch)) {
            if (!word.empty()) { tokens.push_back(word); word.clear(); }
        } else {
            word.push_back(ch);
        }
    }
    if (!word.empty()) tokens.push_back(word);
    return tokens;
} 

vector<string> findWordLCS(const vector<string>& a, const vector<string>& b) {
    int m = a.size(), n = b.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    
    int i = m, j = n;
    vector<string> lcs;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            lcs.push_back(a[i - 1]);
            i--; j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(lcs.begin(), lcs.end());
    return lcs;
}

vector<string> longestContiguous(const vector<string>& a, const vector<string>& b) {
    int m = a.size(), n = b.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    int best = 0, end_i = 0;
    
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                if (dp[i][j] > best) {
                    best = dp[i][j];
                    end_i = i;
                }
            } else {
                dp[i][j] = 0;
            }
        }
    }
    
    if (best == 0) return {};
    vector<string> res;
    for (int k = end_i - best; k < end_i; k++) {
        res.push_back(a[k]);
    }
    return res;
} 

double jaccardSimilarity(const vector<string>& a, const vector<string>& b) {
    unordered_set<string> sa(a.begin(), a.end()), sb(b.begin(), b.end());
    if (sa.empty() && sb.empty()) return 1.0;
    
    int intersection = 0;
    for (const auto& w : sa) {
        if (sb.count(w)) intersection++;
    }
    int unionSize = sa.size() + sb.size() - intersection;
    return unionSize == 0 ? 0.0 : (double)intersection / unionSize;
}

string readMultiline(const string& prompt) {
    cout << prompt << " (Enter empty line to finish):\n";
    string line, total;
    while (getline(cin, line)) {
        if (line.empty()) break;
        total += line + "\n";
    }
    return total;
}

void printWords(const vector<string>& words) {
    for (size_t i = 0; i < words.size(); i++) {
        if (i) cout << ' ';
        cout << words[i];
    }
    if (words.empty()) cout << "[none]";
    cout << '\n';
}

void printLCSAnalysis(const vector<string>& lcs, const vector<string>& words1, const vector<string>& words2, double lcs_score) {
    cout << "\n\n\n";
    cout << "========================================================================\n";
    cout << COLOR_LCS << "                    LCS ALGORITHM ANALYSIS                        " << COLOR_RESET << "\n";
    cout << COLOR_LCS << "            Longest Common Subsequence (Dynamic Programming)       " << COLOR_RESET << "\n";
    cout << "========================================================================\n\n";
    
    cout << "Algorithm Details:\n";
    cout << "  • Name: Longest Common Subsequence (DP)\n";
    cout << "  • Purpose: Finds longest matching word sequence (not necessarily contiguous)\n";
    cout << "  • Complexity: O(m × n) where m,n are word counts\n";
    cout << "  • Use Case: Detects paraphrased or rearranged content\n\n";
    
    cout << "Input Statistics:\n";
    cout << "  • Text 1 Words: " << words1.size() << "\n";
    cout << "  • Text 2 Words: " << words2.size() << "\n";
    cout << "  • LCS Length: " << COLOR_LCS << lcs.size() << " words" << COLOR_RESET << "\n";
    cout << "  • " << COLOR_LCS << "LCS Score: " << fixed << setprecision(2) << lcs_score << "%" << COLOR_RESET << "\n\n";
    
    cout << "Matched Words Sequence:\n";
    cout << "  ";
    if (lcs.empty()) {
        cout << "[none]\n";
    } else {
        for (size_t i = 0; i < lcs.size(); i++) {
            if (i) cout << " → ";
            cout << COLOR_LCS << lcs[i] << COLOR_RESET;
        }
        cout << "\n";
    }
    cout << "\n";
    
    cout << "Risk Assessment:\n";
    if (lcs_score > 50) {
        cout << "  " << COLOR_LCS << "⚠️  HIGH RISK" << COLOR_RESET << ": Significant word-level matching found\n";
    } else if (lcs_score > 25) {
        cout << "  " << COLOR_LCS << "⚡ MEDIUM RISK" << COLOR_RESET << ": Moderate word-level similarity\n";
    } else {
        cout << "  " << COLOR_LCS << "✓ LOW RISK" << COLOR_RESET << ": Minimal word-level matching\n";
    }
    
    cout << "\n========================================================================\n\n\n";
}

void printContiguousAnalysis(const vector<string>& contiguous, const vector<string>& words1, double cont_score) {
    cout << "\n\n\n";
    cout << "========================================================================\n";
    cout << COLOR_CONT << "               CONTIGUOUS ALGORITHM ANALYSIS                      " << COLOR_RESET << "\n";
    cout << COLOR_CONT << "              Longest Contiguous Substring (Sequence Matching)     " << COLOR_RESET << "\n";
    cout << "========================================================================\n\n";
    
    cout << "Algorithm Details:\n";
    cout << "  • Name: Longest Contiguous Substring\n";
    cout << "  • Purpose: Finds longest consecutive matching word sequence\n";
    cout << "  • Complexity: O(m × n) with space optimization\n";
    cout << "  • Use Case: Detects direct text copy-paste without modification\n\n";
    
    cout << "Input Statistics:\n";
    cout << "  • Text 1 Words: " << words1.size() << "\n";
    cout << "  • Sequence Length: " << COLOR_CONT << contiguous.size() << " words" << COLOR_RESET << "\n";
    cout << "  • " << COLOR_CONT << "Contiguous Score: " << fixed << setprecision(2) << cont_score << "%" << COLOR_RESET << "\n\n";
    
    cout << "Matched Consecutive Sequence:\n";
    cout << "  ";
    if (contiguous.empty()) {
        cout << "[none]\n";
    } else {
        for (size_t i = 0; i < contiguous.size(); i++) {
            if (i) cout << " ";
            cout << COLOR_CONT << contiguous[i] << COLOR_RESET;
        }
        cout << "\n";
    }
    cout << "\n";
    
    cout << "Risk Assessment:\n";
    if (cont_score > 50) {
        cout << "  " << COLOR_CONT << "⚠️  HIGH RISK" << COLOR_RESET << ": Long consecutive text copied\n";
    } else if (cont_score > 25) {
        cout << "  " << COLOR_CONT << "⚡ MEDIUM RISK" << COLOR_RESET << ": Moderate consecutive matching\n";
    } else {
        cout << "  " << COLOR_CONT << "✓ LOW RISK" << COLOR_RESET << ": No significant consecutive matches\n";
    }
    
    cout << "\n========================================================================\n\n\n";
}

void printJaccardAnalysis(double jaccard, const vector<string>& words1, const vector<string>& words2, double jaccard_score) {
    unordered_set<string> set1(words1.begin(), words1.end());
    unordered_set<string> set2(words2.begin(), words2.end());
    
    int intersection = 0;
    for (const auto& w : set1) {
        if (set2.count(w)) intersection++;
    }
    int unionSize = set1.size() + set2.size() - intersection;
    
    cout << "\n\n\n";
    cout << "========================================================================\n";
    cout << "\033[1;37;42m" << "                JACCARD ALGORITHM ANALYSIS                       " << "\033[0m" << "\n";
    cout << "\033[1;37;42m" << "            Set-based Similarity (Vocabulary Overlap)             " << "\033[0m" << "\n";
    cout << "========================================================================\n\n";
    
    cout << "Algorithm Details:\n";
    cout << "  • Name: Jaccard Similarity (Set-based)\n";
    cout << "  • Purpose: Measures vocabulary overlap (intersection/union of unique words)\n";
    cout << "  • Complexity: O(m + n) for set operations\n";
    cout << "  • Use Case: Detects vocabulary reuse regardless of order/context\n\n";
    
    cout << "Set Statistics:\n";
    cout << "  • Text 1 Unique Words: " << set1.size() << "\n";
    cout << "  • Text 2 Unique Words: " << set2.size() << "\n";
    cout << "  • Common Unique Words: " << "\033[1;37;42m" << intersection << "\033[0m" << "\n";
    cout << "  • Total Unique Words (Union): " << unionSize << "\n";
    cout << "  • Jaccard Coefficient: " << "\033[1;37;42m" << fixed << setprecision(4) << jaccard << "\033[0m" << "\n";
    cout << "  • " << "\033[1;37;42m" << "Jaccard Score: " << fixed << setprecision(2) << jaccard_score << "%" << "\033[0m" << "\n\n";
    
    cout << "Risk Assessment:\n";
    if (jaccard_score > 50) {
        cout << "  " << "\033[1;37;42m" << "⚠️  HIGH RISK" << "\033[0m" << ": Very similar vocabulary used\n";
    } else if (jaccard_score > 25) {
        cout << "  " << "\033[1;37;42m" << "⚡ MEDIUM RISK" << "\033[0m" << ": Moderate vocabulary overlap\n";
    } else {
        cout << "  " << "\033[1;37;42m" << "✓ LOW RISK" << "\033[0m" << ": Minimal vocabulary overlap\n";
    }
    
    cout << "\n========================================================================\n\n\n";
}

int main() {
    cout << "========================================\n";
    cout << "    Word-Level LCS Plagiarism Checker\n";
    cout << "========================================\n\n";

    string text1 = readMultiline("Enter first text");
    string text2 = readMultiline("Enter second text");

    if (text1.empty() || text2.empty()) {
        cout << "Error: Empty input.\n";
        return 1;
    }

    string clean1 = cleanText(text1);
    string clean2 = cleanText(text2);

    vector<string> words1 = tokenize(clean1);
    vector<string> words2 = tokenize(clean2);

    if (words1.empty() || words2.empty()) {
        cout << "Error: No words found after cleaning.\n";
        return 1;
    }

    vector<string> lcs = findWordLCS(words1, words2);
    vector<string> contiguous = longestContiguous(words1, words2);
    double jaccard = jaccardSimilarity(words1, words2);

    double lcs_score = (words1.size() + words2.size() > 0) 
        ? (2.0 * lcs.size()) / (words1.size() + words2.size()) * 100.0 
        : 0.0;
    
    double contiguous_score = (words1.size() > 0)
        ? ((double)contiguous.size() / words1.size()) * 100.0
        : 0.0;
    
    double jaccard_score = jaccard * 100.0;
    double similarity = (lcs_score + contiguous_score + jaccard_score) / 3.0;

    cout << fixed << setprecision(2);
    cout << "\n========== OVERALL ANALYSIS SUMMARY ==========\n";
    cout << "LCS Score:          " << lcs_score << "%\n";
    cout << "Contiguous Score:   " << contiguous_score << "%\n";
    cout << "Jaccard Score:      " << jaccard_score << "%\n";
    cout << "Overall Similarity: " << similarity << "%\n";
    
    string verdict;
    if (similarity > 75) 
        verdict = "HIGH PLAGIARISM (>75%)";
    else if (similarity > 40)    
        verdict = "MODERATE PLAGIARISM (40-75%)";
    else if (similarity > 20)
        verdict = "LOW PLAGIARISM (20-40%)";
    else
        verdict = "NO PLAGIARISM (<20%)";
    
    cout << "\nVerdict: " << verdict << "\n";
    cout << "============================================\n";
    
    printLCSAnalysis(lcs, words1, words2, lcs_score);
    printContiguousAnalysis(contiguous, words1, contiguous_score);
    printJaccardAnalysis(jaccard, words1, words2, jaccard_score);
    
    return 0;
}