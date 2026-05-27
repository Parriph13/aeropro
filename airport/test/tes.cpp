#include <iostream>
#include <string>

int main() {
    char s1 = 'A';
    char s2 =  'B';
    char s3;

    if (s1 < s2) {
        s3 = s1;
    } else {
        s3 = s2;
    }

    std:: cout << s3 << std::endl;
    return 0;
}