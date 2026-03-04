/********************************** (C) COPYRIGHT *******************************
* File Name          : RingMem.C
* Author             : Hikari
* Version            : V1.4
* Date               : 2019/12/20
* Description        : 如果使用中断需注意开关中断
            
*******************************************************************************/

/*********************************************************************
 * INCLUDES
 */
#include "RingMem.h"

/*********************************************************************
 * GLOBAL VARIABLES
 */

/*********************************************************************
 * PUBLIC FUNCTIONS
 */

/*********************************************************************
 * @fn      RingMemInit
 *
 * @brief   初始化
 *
 * @param   none
 *
 * @return  none
 */
void RingMemInit( RingMemParm *Parm, uint8 *StartAddr, uint32 MaxLen )
{
	Parm->pData		= StartAddr;
	Parm->pWrite 	= StartAddr;
	Parm->pRead  	= StartAddr;
	Parm->RemanentLen = MaxLen;
	Parm->CurrentLen 	= 0;
	Parm->pEnd	  = StartAddr + MaxLen;
  Parm->MaxLen  = MaxLen;
}

/*********************************************************************
 * @fn      RingMemWrite
 *
 * @brief   往里写
 *
 * @param   none
 *
 * @return  none
 */
__HIGH_CODE
uint8 RingMemWrite( RingMemParm *Parm, uint8 *pData, uint32 len )
{
	uint32 i,edgelen;

	if( len > Parm->RemanentLen )							//要写长度超了
		return !SUCCESS;
	
	edgelen = Parm->pEnd - Parm->pWrite;			//计算剩余到边界的长度
	
	if( len > edgelen )
	{
		for(i=0; i<edgelen; i++)
		{
			*Parm->pWrite++ = *pData++;		
		}
		Parm->pWrite = Parm->pData;	
		for(i=0; i<(len-edgelen); i++)
		{
			*Parm->pWrite++ = *pData++;		
		}		
	}
	else
	{
		for(i=0; i<len; i++)
		{
			*Parm->pWrite++ = *pData++;
		}
	}
	
	Parm->RemanentLen -= len;	
	Parm->CurrentLen 	+= len;	
	return SUCCESS;
}

/*********************************************************************
 * @fn      RingMemRead
 *
 * @brief   往外读
 *
 * @param   none
 *
 * @return  none
 */
__HIGH_CODE
uint8 RingMemRead( RingMemParm *Parm, uint8 *pData, uint32 len )
{
	uint32 i,edgelen;
	
	if( len > Parm->CurrentLen )						//能读长度不够
		return !SUCCESS;
	
	edgelen = Parm->pEnd - Parm->pRead;			//计算剩余到边界的长度
	
	if( len > edgelen )
	{
		for(i=0; i<edgelen; i++)
		{
			*pData++ = *Parm->pRead++;		
		}
		Parm->pRead = Parm->pData;	
		for(i=0; i<(len-edgelen); i++)
		{
			*pData++ = *Parm->pRead++;		
		}
	}
	else
	{
		for(i=0; i<len; i++)
		{
			*pData++ = *Parm->pRead++;		
		}
	}
	
	Parm->RemanentLen += len;
	Parm->CurrentLen 	-= len;	
	return SUCCESS;
}

/*********************************************************************
 * @fn      RingMemCopy
 *
 * @brief   读了不删
 *
 * @param   none
 *
 * @return  none
 */
__HIGH_CODE
uint8 RingMemCopy( RingMemParm *Parm, uint8 *pData, uint32 len )
{
	uint32 i,edgelen;
	uint8 *pRead = Parm->pRead;
	
	if( len > Parm->CurrentLen )						//能复制的长度不够
		return !SUCCESS;
	
	edgelen = Parm->pEnd - Parm->pRead;			//计算剩余到边界的长度
	
	if( len > edgelen )
	{
		for(i=0; i<edgelen; i++)
		{
			*pData++ = *pRead++;		
		}
		pRead = Parm->pData;	
		for(i=0; i<(len-edgelen); i++)
		{
			*pData++ = *pRead++;		
		}
	}
	else
	{
		for(i=0; i<len; i++)
		{
			*pData++ = *pRead++;		
		}
	}
	
	return SUCCESS;
}

/*********************************************************************
 * @fn      RingMemDelete
 *
 * @brief   直接删
 *
 * @param   none
 *
 * @return  none
 */
__HIGH_CODE
uint8 RingMemDelete( RingMemParm *Parm, uint32 len )
{
	uint32 edgelen;
	
	if( len > Parm->CurrentLen )						//能删除长度不够
		return !SUCCESS;
	
	edgelen = Parm->pEnd - Parm->pRead;			//计算剩余到边界的长度
	
	if( len > edgelen )
	{
		Parm->pRead+=edgelen;		
		Parm->pRead = Parm->pData;	
		Parm->pRead+=(len-edgelen);		
	}
	else
	{
		Parm->pRead+=len;		
	}
	
	Parm->RemanentLen += len;
	Parm->CurrentLen 	-= len;	
	return SUCCESS;
}

/*********************************************************************
 * @fn      RingAddInStart
 *
 * @brief   向缓冲区开始处添加数据
 *
 * @param   none
 *
 * @return  none
 */
uint8 RingAddInStart( RingMemParm *Parm, uint8 *pData, uint32 len )
{
	uint32 i,edgelen;
	
	if( len > Parm->RemanentLen )							//要写长度的超了
		return !SUCCESS;
	
	edgelen = Parm->pRead - Parm->pData;			//计算剩余到边界的长度
	
	if( len > edgelen )
	{
		for(i=0; i<edgelen; i++)
		{
			*Parm->pRead-- = *pData++;		
		}
		Parm->pRead = Parm->pData + Parm->MaxLen;	
		for(i=0; i<(len-edgelen); i++)
		{
			*Parm->pRead-- = *pData++;		
		}
	}
	else
	{
		for(i=0; i<len; i++)
		{
			*Parm->pRead-- = *pData++;
		}
	}
	
	Parm->RemanentLen -= len;
	Parm->CurrentLen 	+= len;	
	return SUCCESS;
}

/*********************************************************************
 * @fn      RingCopyOneData
 *
 * @brief   以首地址为基础返回第几个数据
 *
 * @param   none
 *
 * @return  none
 */
__HIGH_CODE
uint8 RingReturnSingleData( RingMemParm *Parm, uint32 Num )
{
  uint32 edgelen;
  
  if( Parm->RemanentLen < Parm->MaxLen )
  {    
    edgelen = Parm->pEnd - Parm->pRead;        
    if( Num >= edgelen )
    {
      return Parm->pData[Num - edgelen];
    }
    else
    {
      return Parm->pRead[Num];
    }
  }
  else
    return 0;
}
/*********************************************************************
*********************************************************************/
