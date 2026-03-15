#include "ProgressTracker.h"

ProgressTracker::ProgressTracker(float w) {

    weight = w;
}

void ProgressTracker::showProgress() {

    std::cout<<"\nCurrent Weight: "<<weight<<"\n";
}