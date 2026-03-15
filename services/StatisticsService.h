#pragma once
#include <vector>
#include <iostream>

class Member;
class Trainer;

class StatisticsService {
public:
    int   totalMembers(const std::vector<Member*>& members) const;
    int   totalTrainers(const std::vector<Trainer*>& trainers) const;
    float averageBMI(const std::vector<Member*>& members) const;
    void  displayStatistics(const std::vector<Member*>& members,
                            const std::vector<Trainer*>& trainers) const;
};
