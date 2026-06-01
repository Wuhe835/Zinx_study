#include "ZinxTimerChannel.h"
#include<sys/timerfd.h>
using namespace std;
bool ZinxTimerChannel::Init()
{
	bool bRet = false;
	int iFd = timerfd_create(CLOCK_MONOTONIC, 0);
	if (iFd >= 0) {
		/*设置定时周期*/
		struct itimerspec period = {
			{1,0},{1,0}
		};
		if (0 == timerfd_settime(iFd,0,&period,NULL)) {
			bRet = true;
			m_TimerFd = iFd;
		}

	}
	return bRet;
}
/*读取超时次数*/
bool ZinxTimerChannel::ReadFd(std::string& _input)
{
	bool bRet = false;
	char buff[8] = { 0 };
	if (sizeof(buff) == read(m_TimerFd, buff, sizeof(buff))) {
		bRet = true;
		_input.assign(buff, sizeof(buff));
	}
	return  bRet;
}

bool ZinxTimerChannel::WriteFd(std::string& _output)
{
	return false;
}
/*关闭文件描述符*/
void ZinxTimerChannel::Fini()
{
	close(m_TimerFd);
	m_TimerFd = -1;
}
/*返回当前的文件描述符*/
int ZinxTimerChannel::GetFd()
{
	return m_TimerFd;
}

std::string ZinxTimerChannel::GetChannelInfo()
{
	return "TimerFd";
}
 TimerOutMng TimerOutMng::single;

/*返回处理超时函数的对象*/
AZinxHandler* ZinxTimerChannel::GetInputNextStage(BytesMsg& _oInput)
{
	return &TimerOutMng::GetInstance();
}
  ZinxTimerChannel::~ZinxTimerChannel() {}
  vector<list<TimerOutMng*>>m_timer_wheel;
  TimerOutMng::TimerOutMng()
  {
	  /*创建10个齿*/
	  for (int i = 0; i < 10; i++) {
		  list<TimerOutProc*>tmp;
		  m_timer_wheel.push_back(tmp);
	  }
  }

  IZinxMsg* TimerOutMng::InternelHandle(IZinxMsg& _oInput)
  {
	  unsigned iTimeroutCount = 0;
	  GET_REF2DATA(BytesMsg, obytes, _oInput);
	  obytes.szData.copy((char*)&iTimeroutCount, sizeof(iTimeroutCount), 0);
	  while (iTimeroutCount-->0)
	  {
		  cur_index++;
		  cur_index %= 10;
		  list<TimerOutProc*>m_cache;
		  /*遍厉当前刻度所有节点，指向处理函数或圈数减1*/
		  for (auto itr = m_timer_wheel[cur_index].begin(); itr != m_timer_wheel[cur_index].end();) {
			  if ((*itr)->iCount <= 0) {
				  /*缓存待处理的节点*/
				  m_cache.push_back(*itr);
				  (*itr)->Proc();
				  auto ptemp = *itr;
				  itr = m_timer_wheel[cur_index].erase(itr);
				  AddTask(ptemp);
			  }
			  else {
				  (*itr)->iCount--;
				  ++itr;
			  }
		  }
		  /*移动刻度*/

		/*统一处理超时任务*/
		  for (auto task : m_cache) {
			  task->Proc();
		  }
	  }

	  return nullptr;
  }

  AZinxHandler* TimerOutMng::GetNextHandler(IZinxMsg& _oNextMsg)
  {
	  return nullptr;
  }

  void TimerOutMng::AddTask(TimerOutProc* _ptask)
  {
	 /*计算当前任务需要放在那个齿上*/
	  int index = (_ptask->GetTimeSec() + cur_index) % 10;
	  /*把任务放在齿上*/
	  m_timer_wheel[index].push_back(_ptask);
	  /*计算所需圈数*/
	  _ptask->iCount = _ptask->GetTimeSec()/10;
  }

  void TimerOutMng::DelTask(TimerOutProc* _ptask)
  {
	/*遍历所有齿，删除任务*/
	  for (auto &chi : m_timer_wheel) {
		  for (auto task : chi) {
			  if (task == _ptask) {
				  chi.remove(_ptask);
				  return;
			  }
			
		  }
	  }
  }
