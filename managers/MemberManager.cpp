#include "MemberManager.h"
#include "Member.h"
#include <algorithm>

void MemberManager::registerMember(Member *m) { members.push_back(m); }

Member *MemberManager::getMember(int id) const {
  for (Member *m : members)
    if (m->getMemberId() == id)
      return m;
  return nullptr;
}
void MemberManager::updateMember(int id, float h, float w) {
  Member *m = getMember(id);
  if (m)
    m->updateProfile(h, w);
  else
    std::cout << "Member not found.\n";
}
void MemberManager::deleteMember(int id) {
  members.erase(
      std::remove_if(members.begin(), members.end(),
                     [id](Member *m) { return m->getMemberId() == id; }),
      members.end());
}
std::vector<Member *> MemberManager::getAllMembers() const { return members; }
