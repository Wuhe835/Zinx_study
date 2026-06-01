#pragma once
#include <zinx.h>
class EchoRole :
    public Irole
{


public:

    EchoRole();
    virtual ~EchoRole();

    // 通过 Irole 继承
    bool Init() override;
    UserData* ProcMsg(UserData& _poUserData) override;
    void Fini() override;
};

class OutputCtrl :public Irole {
    // 通过 Irole 继承
    bool Init() override;
    UserData* ProcMsg(UserData& _poUserData) override;
    void Fini() override;
    Ichannel* pOut = NULL;
};
class DatePreRole :public Irole {
    // 通过 Irole 继承
    bool Init() override;
    UserData* ProcMsg(UserData& _poUserData) override;
    void Fini() override;
    bool needAdd = false;
};