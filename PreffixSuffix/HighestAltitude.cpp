
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int largestAltitude(vector<int>& gain) {

        int currentAltitude = 0;
        int highestPoint = currentAltitude;

        for (int altitudeGain : gain) {

            currentAltitude += altitudeGain;

            highestPoint = max(highestPoint, currentAltitude);
        }

        return highestPoint;
    }
};

int main() {

    vector<int> gain = {-5, 1, 5, 0, -7};

    Solution obj;

    cout << "Highest Altitude: "
         << obj.largestAltitude(gain) << endl;

    return 0;
}