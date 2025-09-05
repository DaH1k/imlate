#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

bool isPrime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++) if (n % i == 0) return false;
    return true;
}

int main() {
    ofstream create("numbers.txt");
    cout << "Enter numbers (end with 0): ";
    int num;
    while (cin >> num && num != 0) {
        create << num << " ";
    }
    create.close();

    ifstream fin("numbers.txt");
    vector<int> nums;
    while (fin >> num) nums.push_back(num);
    fin.close();

    if (nums.empty()) {
        cout << "No numbers entered!" << endl;
        return 0;
    }

    int count = nums.size(), sum = 0, even = 0, odd = 0;
    int minVal = nums[0], maxVal = nums[0];
    for (int n : nums) {
        sum += n;
        if (n < minVal) minVal = n;
        if (n > maxVal) maxVal = n;
        if (n % 2 == 0) even++; else odd++;
    }
    double avg = (double)sum / count;

    ofstream fout("stats.txt");
    fout << "Count: " << count << endl;
    fout << "Sum: " << sum << endl;
    fout << "Average: " << avg << endl;
    fout << "Min: " << minVal << endl;
    fout << "Max: " << maxVal << endl;
    fout << "Even: " << even << endl;
    fout << "Odd: " << odd << endl;

    fout << "Primes: ";
    for (int n : nums) if (isPrime(n)) fout << n << " ";
    fout << endl;

    int k;
    cout << "Enter k: ";
    cin >> k;
    fout << "Divisible by " << k << ": ";
    for (int n : nums) if (n % k == 0) fout << n << " ";
    fout << endl;
    fout.close();

    sort(nums.begin(), nums.end());
    ofstream fs("sorted.txt");
    for (int n : nums) fs << n << " ";
    fs.close();

    cout << "Done! Check stats.txt and sorted.txt" << endl;
    return 0;
}
