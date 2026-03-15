#pragma once
#include <vector>

class Trainer;

class TrainerManager {
private:
    std::vector<Trainer*> trainers;

public:
    void                   registerTrainer(Trainer* t);
    Trainer*               getTrainer(int trainerId) const;
    std::vector<Trainer*>  getAvailableTrainers() const;
    std::vector<Trainer*>  getAllTrainers() const;
};
