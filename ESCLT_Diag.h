#ifndef __ESCLT_DIAG_H
#define __ESCLT_DIAG_H

#include "rayanmessage.h"
#include "Algorithm.h"

class ESCLT_Diag : public BaseAlgorithm
{
public:
	virtual bool InternalSwitchCase(CommandAdorner* Command);
	const static u16 Class_ID;
	ESCLT_Diag(void);
	~ESCLT_Diag(void);
  
  bool Configuration(CommandAdorner* Command);
  bool DateConfiguration(CommandAdorner* Command);
  bool MachinCode(CommandAdorner* Command);
  bool Keyboard_Actuator(CommandAdorner* Command);
private:
bool delay_exitsuported(u32 delay, char* msg, bool show_timer);	
};
#endif //__ESCLT_Diag_H
