#include "CmdCheck.h"
#include"CmdMsg.h"
#include"EchoRole.h"
using namespace std;

CmdCheck::CmdCheck() {}
CmdCheck::~CmdCheck() {}

CmdCheck* CmdCheck::poSingle = new CmdCheck();
UserData* CmdCheck::raw2request(std::string _szInput)
{
    if ("exit" == _szInput) {
        ZinxKernel::Zinx_Exit();
        return NULL;
    }
    auto pret = new CmdMsg();
    pret->szUserData = _szInput;
    if (_szInput == "open" ) {
        pret->isCmd = true;
        pret->isOpen = true;
    }
    if (_szInput == "close") {
        pret->isCmd = true;
        pret->isOpen = false;
    }
    if (_szInput == "date") {
        pret->needDatePre = true;
        pret->isCmd = true;
    }
    if (_szInput == "cleardate") {
        pret->isCmd = true;
        pret->needDatePre = false;
    }
    return pret;
}

std::string* CmdCheck::response2raw(UserData& _oUserData)
{
    GET_REF2DATA(CmdMsg,output , _oUserData);
    return  new string(output.szUserData);
}

Irole* CmdCheck::GetMsgProcessor(UserDataMsg& _oUserDataMsg)
{
    szOutChannel = _oUserDataMsg.szInfo;
    if (szOutChannel == "stdin") {
        szOutChannel = "stdout";
    }
    auto rolelist = ZinxKernel::Zinx_GetAllRole();
    auto pCmdMsg = dynamic_cast<CmdMsg*>(_oUserDataMsg.poUserData);
    /*读取当前消息是否是命令*/
    bool isCmd = pCmdMsg->isCmd;
    Irole* pRetRole = NULL;

    for (auto prole : rolelist) {
        if (isCmd) {
            auto  pOutCtrl = dynamic_cast<OutputCtrl*>(prole);
            if (NULL != pOutCtrl) {
                pRetRole = pOutCtrl;
                break;
            }
        }
        else {
            auto  pDate = dynamic_cast<DatePreRole*>(prole);
            if (NULL != pDate) {
                pRetRole = pDate;
                break;
            }
        }
  
    }
    return pRetRole;
}

Ichannel* CmdCheck::GetMsgSender(BytesMsg& _oBytes)
{
   
    return ZinxKernel::Zinx_GetChannel_ByInfo(szOutChannel);
}
