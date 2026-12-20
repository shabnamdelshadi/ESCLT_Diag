using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using USILogicLayer.Protocol;
using Extensions.ByteArrayExtensions;
using DataAccessLayer;
using System.Threading;
using System.IO;
using Extensions.Loggers;
using USILogicLayer.Algorithms.Algorithm_Forms;
using System.Diagnostics;
using USILogicLayer.Algorithms;


namespace USILogicLayer.Algorithms
{
    public class ESCLT_Diag : Algorithm
    {
        public ESCLT_Diag(RayanDataModelDataSet.ECURow ECU, LogicManager logicManager)
                                                                            : base(ECU, logicManager)
        {
            Messages["ESCLT_Diag_Canceled", Language.English] = "Operation canceled by user.";
            Messages["ESCLT_Diag_Canceled", Language.Farsi] = "عملیات توسط کاربر لغو شد";

            Messages["ESCLT_Diag_EnterDate", Language.English] = " EnterDate ";
            Messages["ESCLT_Diag_EnterDate", Language.Farsi] = " تاریخ را وارد کنید ";

            Messages["ESCLT_Diag_ECU_done", Language.English] = " Operation done ";
            Messages["ESCLT_Diag_ECU_done", Language.Farsi] = " مقادیر وارد شده به درستی ثبت شد ";

            Messages["ESCLT_Diag_OperationFailed", Language.English] = " Operation failed! ";
            Messages["ESCLT_Diag_OperationFailed", Language.Farsi] = " عملیات با موفقیت انجام نشد! ";

            Messages["ESCLT_Diag_tryagain", Language.English] = "Try again later";
            Messages["ESCLT_Diag_tryagain", Language.Farsi] = "در فرصتی دیگر دوباره تلاش نمایید";

            Messages["ESCLT_Diag_EnterRemoteCount", Language.English] = " Enter the number of remotes, from 1 to 4. ";
            Messages["ESCLT_Diag_EnterRemoteCount", Language.Farsi] = " تعداد ریموت را وارد کنید، 1 تا 4 عدد. ";

            Messages["MP5_T9_Diag_tryagain", Language.English] = " Perform the operation only when the ECU is raw (unlocked). Otherwise, the check engine light may turn on. The engine must be off and the ignition on.";
            Messages["MP5_T9_Diag_tryagain", Language.Farsi] = " تنها در صورتی عملیات را انجام دهید که ای‌سی‌یو خام باشد. در غیر این صورت ممکن است چراغ چک روشن شود. موتور خاموش و سوییچ باز باشد";
        }
    }
}