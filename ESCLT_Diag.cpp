#include "ESCLT_Diag.h"//Delshadi
#include "MSG_ESCLT_Diag.h"
#include "ArrayTools.h"
#include "OtherHeader\ESCLT_Diag_OH.h"
#include "UsefulMethods.h"

ESCLT_Diag::ESCLT_Diag(void)
{
}
ESCLT_Diag::~ESCLT_Diag(void)
{
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool ESCLT_Diag::Configuration(CommandAdorner* Command)
{     
    byte response[255] = {};
		byte start [2]={0x10,0x03};
	 if ((OBDii.Send_Receive(sizeof(start), start, response, sizeof(response)) == null) || (response[0] == 0x7F))
	 return false;
	 if (!OBDii.Security_Pass(Command, 1))
			{
					Manager.BreakFlag = true;
					Command->State.IsFaulty = true;
					return false;
			}
	const uint8_t number_of_variable = 1; 
	while (true)
	{
		for (byte i = 2; i < Command->DB->LengthOfSendingFrames; i++)
		{
			CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, i);

			if ((OBDii.Send_Receive(sendFrame->Lengh, sendFrame->ByteFrame, response, sizeof(response)) == null) || (response[0] == 0x7F))
				MarkInvalidVariablesAndSetBody(Command, sendFrame->ExpectingBodyLength, 0);
			else
				BodyConcat(Command, response, sendFrame->ExpectingBodyLength);
		}
		ShowVar var[number_of_variable + 1];
		Setvariables(Command, var, number_of_variable);

		if (!OnGetVariablesData(Command, var))
		{
			if (Manager.BreakFlag)
			{
				Manager.BreakFlag = false;
				Restart();
				return false;
			}
			else
				continue;
		}
		for (u8 i = 0; i < number_of_variable; i++)
		{
			if (!var[i].State.IsChanged)
				continue;
			var[i].State.IsChanged = false;
			CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, 2);
			byte send_buff[20] = { 0x2E, sendFrame->ByteFrame[1],sendFrame->ByteFrame[2]};
			switch (i)
			{
			case 0:    
    			
			{
				memcpy(send_buff + 3,(byte*)var[i].Value,Command->Variables[i]->DB->Length);   			 
				if ((OBDii.Send_Receive(sendFrame->ExpectingBodyLength, send_buff, response, sizeof(response)) == NULL) || (response[0] == 0x7F))
					OnShowMessage_Messages(ESCLT_Diag_OperationFailed, None, false);
				Sleep(500);
				Restart();
				break;
				}
	  	}	
		}		
	}		
 return true;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool ESCLT_Diag::MachinCode(CommandAdorner* Command)
{
  byte response [255]={};
 byte start [2]={0x10,0x03};
 if ((OBDii.Send_Receive(sizeof(start), start, response, sizeof(response)) == null) || (response[0] == 0x7F))
 return false;
 if (!OBDii.Security_Pass(Command, 1))
 {
    Manager.BreakFlag = true;
    Command->State.IsFaulty = true;
    return false;
 } 
  
	byte input[20] = {};

    for (u8 i = 0; i < 20; i++)
    {
			  char MSG[30]={};
        sprintf(MSG, "Enter byte %d (00-FF)", i + 1);
        input[i] = GetHexDataDialog(MSG, 0, 0xFF);
    }
	byte write[23]={0x2E ,0xF1 ,0xA8 ,input[0] ,input[1] ,input[2] ,input[3] ,input[4] ,input[5] ,input[6] ,input[7] ,input[8] ,input[9] ,input[10] ,input[11] ,input[12] ,input[13] ,input[14] ,input[15] ,input[16] ,input[17] ,input[18],input[19]};
	if ((OBDii.Send_Receive(sizeof(write), write, response, sizeof(response)) == null) || (response[0] == 0x7F))
 		return false;
	return true;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool ESCLT_Diag::DateConfiguration(CommandAdorner* Command)
{
	  byte response[255] = {};
		byte start[2] = {0x10, 0x03};
    OBDii.Send_Receive(sizeof(start), start, response, sizeof(response));
		if (!OBDii.Security_Pass(Command, 1))
    {
        Manager.BreakFlag = true;
        Command->State.IsFaulty = true;
    }
	const uint8_t number_of_variable = 1; 
	while (1)
	{
		for (byte i = 2; i < Command->DB->LengthOfSendingFrames; i++)
		{
			CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, i);
			if ((OBDii.Send_Receive(sendFrame->Lengh, sendFrame->ByteFrame, response, sizeof(response)) == null) || (response[0] == 0x7F))
				MarkInvalidVariablesAndSetBody(Command, sendFrame->ExpectingBodyLength, 0);
			else
				BodyConcat(Command, response, sendFrame->ExpectingBodyLength);
		}
		ShowVar var[number_of_variable + 1];
		Setvariables(Command, var, number_of_variable);
		u8 Selected_Item = OnGetVariablesData(Command, var, Return_SelectedInx);
		if (Manager.BreakFlag == true)
		{
			Manager.BreakFlag = false;
			return false;
		}
		CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, Selected_Item);
		byte send_buff[7] = { 0x2E, 0xF1, 0x9D };
		switch (Selected_Item)
		{
		case 0:   		
		{
				u8 time [7] = {};
				UsefulMethods::DateTime_Now(time);          // yyMMddHHmm
				for(u8 i=0; i<3; i++)
				{
						time[i] = (time[i] / 10) * 16 + (time[i] % 10);
				}
				u16 year = 0x2000 + time[0];
				GetDateDataDialog_Hex(Messages(ESCLT_Diag_EnterDate), &year, &time[1], &time[2], true);			
				if (Manager.BreakFlag)
				{
						Manager.BreakFlag = false;
						continue;
				}


				send_buff[3] = 0x20;          
				send_buff[4] = (u8)year;        
				send_buff[5] = time[1];        
				send_buff[6] = time[2];        
		}
		break;
		default:
				break;
		}
		if ((OBDii.Send_Receive(sizeof(send_buff), send_buff, response, sizeof(response)) == NULL) || (response[0] == 0x7F))
		{
			OnShowMessage_Messages(ESCLT_Diag_OperationFailed, None, false);	
		}
		Sleep(500);
		Restart();
	}
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Actuatore
bool ESCLT_Diag::Keyboard_Actuator(CommandAdorner* Command)
{
	  byte response[255] = {};
		byte start[2] = {0x10, 0x03};
    OBDii.Send_Receive(sizeof(start), start, response, sizeof(response));
		if (!OBDii.Security_Pass(Command, 1))
    {
        Manager.BreakFlag = true;
        Command->State.IsFaulty = true;
    }
	CommandAdorner::SendingFrame_ByteArrayFrame_structure* sendFrame = Command_SendingFrames(Command, 0);
	if ((OBDii.Send_Receive(sendFrame->Lengh, sendFrame->ByteFrame, response, sizeof(response)) == null) || (response[0] == 0x7F))
			return false;
	if (!OBDii.Security_Pass(Command, 1))
    {
		Manager.BreakFlag = true;
		Command->State.IsFaulty = true;
    }
	char MSG[20] = "";
	sprintf(MSG, "0 - %s", "299");
	int Output = (int)GetDecimalDataDialog(MSG, 0, 299); 
	if ((Command->DB->FaultCodeLength) == 0)
	Output = (u16)(Output *17.77);	
	byte send_buff[6] = { sendFrame->ByteFrame[0], sendFrame->ByteFrame[1], sendFrame->ByteFrame[2], sendFrame->ByteFrame[3],(u8)(Output>>8),(u8)(Output)};
	if ((OBDii.Send_Receive(sizeof(send_buff), send_buff, response, sizeof(response)) == null) || (response[0] == 0x7F))
		return false;
	delay_exitsuported(5000, null, true);	
	OBDii.Send_Receive(Command_SendingFrames(Command, 3)->Lengh, Command_SendingFrames(Command, 3)->ByteFrame, response, sizeof(response));
	return true;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool ESCLT_Diag::delay_exitsuported(u32 delay, char* msg, bool show_timer)
{
	u16 cunt = 10;
	char msg_2[255] = "";
	MSG_Redraw redraw = MSG_Redraw_true;
	while (delay && !Manager.BreakFlag)
	{
		Sleep(100);
		if ((msg || show_timer) && cunt == 10)
		{
			if (msg) sprintf(msg_2, "%s\n%s: [%02d : %02d]", (msg == null ? "" : msg), "Remaining Time", (delay / 60000), (delay % 60000) / 1000);
			else sprintf(msg_2, "%s: [%02d : %02d]", "Remaining Time", (delay / 60000), (delay % 60000) / 1000);
			OnShowMessage(msg_2, NoneWithoutWait, false, redraw);
			cunt = 0;
		}
		redraw = MSG_Redraw_false;
		cunt++;
		delay -= 100;
	}
	if (Manager.BreakFlag)
	{
		Manager.BreakFlag = false;
		GetLastKey();
		return false;
	}
	Sleep(delay % 100);
	return true;
}


