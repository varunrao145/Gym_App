#pragma once
#include <vector>

class Member;

class MemberManager {
private:
    std::vector<Member*> members;

public:
    void                  registerMember(Member* m);
    Member*               getMember(int memberId) const;
    void                  updateMember(int memberId, float height, float weight);
    void                  deleteMember(int memberId);
    std::vector<Member*>  getAllMembers() const;
};
