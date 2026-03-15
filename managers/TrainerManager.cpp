#include "TrainerManager.h"
#include "Trainer.h"

void TrainerManager::registerTrainer(Trainer *t) { trainers.push_back(t); }

Trainer *TrainerManager::getTrainer(int id) const {
  for (Trainer *t : trainers)
    if (t->getTrainerId() == id)
      return t;
  return nullptr;
}
std::vector<Trainer *> TrainerManager::getAvailableTrainers() const {
  std::vector<Trainer *> avail;
  for (Trainer *t : trainers)
    if (t->canAcceptMoreMembers())
      avail.push_back(t);
  return avail;
}
std::vector<Trainer *> TrainerManager::getAllTrainers() const {
  return trainers;
}
