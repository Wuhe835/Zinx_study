#include<zinx.h>
#include<iostream>
#include"SdInOutChannel.h"
#include"EchoRole.h"
#include<ZinxTCP.h>
#include"ZinxTimerChannel.h"
using namespace  std;
/*读标准输入，回显到标准输出*/
/*创建标准输出通道*/
class TestStdout :public Ichannel {
	// 通过 Ichannel 继承
	bool Init() override
	{
		return true;
	}
	bool ReadFd(std::string& _input) override
	{
		return false;
	}
	bool WriteFd(std::string& _output) override
	{
		cout << _output << endl;
		return true;
	}
	void Fini() override
	{
	}
	int GetFd() override
	{
		return 1;
	}
	std::string GetChannelInfo() override
	{
		return "stdout";
	}
	AZinxHandler* GetInputNextStage(BytesMsg& _oInput) override
	{
		return nullptr;
	}
}*poOut=new TestStdout();

/*2-写功能处理类*/
class Echo :public AZinxHandler {

	//通过AZinxHandler继承
	IZinxMsg* InternelHandle(IZinxMsg& _oInput) override
	{
		/*回显到标准输出*/
		GET_REF2DATA(BytesMsg, input, _oInput);
		ZinxKernel::Zinx_SendOut(input.szData, *poOut);
		return nullptr;
	}
	AZinxHandler* GetNextHandler(IZinxMsg& _oNextMsg) override
	{
		return nullptr;
	}
}*poEcho = new Echo();

class ExitFramework :public AZinxHandler {
	// 通过 AZinxHandler 继承
	IZinxMsg* InternelHandle(IZinxMsg& _oInput) override
	{
		GET_REF2DATA(BytesMsg, obyte, _oInput);
		if (obyte.szData == "exit") {
			ZinxKernel::Zinx_Exit();
			return NULL;
		}
		return new BytesMsg(obyte);
	}
	AZinxHandler* GetNextHandler(IZinxMsg& _oNextMsg) override
	{
		return poEcho;
	}
}*poExit=new ExitFramework();
class AddDate :public AZinxHandler {
	// 通过 AZinxHandler 继承
	IZinxMsg* InternelHandle(IZinxMsg& _oInput) override
	{
		time_t tmp;
		time(&tmp);
		GET_REF2DATA(BytesMsg, oBytes, _oInput);
		string szNew = string(ctime(&tmp)) + oBytes.szData;
		BytesMsg* pret = new BytesMsg(oBytes);
		pret->szData = szNew;
		return pret;
	}
	AZinxHandler* GetNextHandler(IZinxMsg& _oNextMsg) override
	{
		return poEcho;
	}
}*poAddDate = new AddDate();
class CmdHandler :public AZinxHandler {
	// 通过 AZinxHandler 继承
	int status = 0;
	IZinxMsg* InternelHandle(IZinxMsg& _oInput) override
	{
		/*判断是否是open还是close，执行不同操作*/
		GET_REF2DATA(BytesMsg, oBytes, _oInput);
		if (oBytes.szData == "open") {
			ZinxKernel::Zinx_Add_Channel(*poOut);
			return NULL;
		}
		else if (oBytes.szData == "close") {
			ZinxKernel::Zinx_Del_Channel(*poOut);
			return nullptr;
		}
		else if (oBytes.szData == "date") {
			status = 1;
		}
		else if (oBytes.szData == "clear") {
			status = 0;
		}
		return new BytesMsg(oBytes);
	}
	/*根据消息的不同，选择不同的处理方式*/
	AZinxHandler* GetNextHandler(IZinxMsg& _oNextMsg) override
	{
	
		GET_REF2DATA(BytesMsg, oBytes, _oNextMsg);
		if (oBytes.szData == "exit") {
			return poExit;
		}
		else {
			if (0 == status) {
				return poEcho;
			}
			else {
				return poAddDate;
			}
		}
	}
}*poCmd = new CmdHandler();

/*3-写通道类*/
class Teststdin :public Ichannel {
	/*通过Ichannel继承*/
	bool Init() override
	{
		return true;
	}
	bool ReadFd(std::string& _input) override
	{
		std::cin >> _input;
		return true;
	}
	bool WriteFd(std::string& _output) override
	{
		return false;
	}
	void Fini() override
	{
	}
	int GetFd() override
	{
		return 0;
	}
	std::string GetChannelInfo() override
	{
		return "stdin";
	}
	AZinxHandler* GetInputNextStage(BytesMsg& _oInput) override
	{
		return poCmd;
	}
};

int main() {
	/*1-初始化框架*/
 ZinxKernel::ZinxKernelInit();
 /*4-将通道类写入框架*/
 ZinxKernel::Zinx_Add_Channel(*(new StdInChannel()));
 ZinxKernel::Zinx_Add_Channel(*(new StdOutChannel()));
 ZinxKernel::Zinx_Add_Channel(*(new ZinxTCPListen(5111, new myFact())));
 ZinxKernel::Zinx_Add_Channel(*(new ZinxTimerChannel()));
 ZinxKernel::Zinx_Add_Role(*(new EchoRole()));
 ZinxKernel::Zinx_Add_Role(*(new DatePreRole()));
 ZinxKernel::Zinx_Add_Role(*(new OutputCtrl()));
 
 /*5-运行框架*/
 ZinxKernel::Zinx_Run();
 ZinxKernel::ZinxKernelFini();
 return 0;
}