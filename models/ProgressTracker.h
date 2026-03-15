#pragma once
#include <iostream>

class ProgressTracker {

private:

    float weight;

public:

    ProgressTracker(float w);

    void showProgress();
};