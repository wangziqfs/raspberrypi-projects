/**
 * @copyright (C) 2017 Melexis N.V.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */
#include <stdio.h>
#include "i2c.h"
#include "MLX90641_I2C_Driver.h"



void MLX90641_I2CInit()
{   
    MX_I2C2_Init();
}

int MLX90641_I2CGeneralReset(void)
{    
//    int ack;
//    char cmd[2] = {0,0};
//    
//    cmd[0] = 0x00;
//    cmd[1] = 0x06;    

//    
//    HAL_Delay(5);
//    ack = i2c.write(cmd[0], &cmd[1], 1, 0);
//    
//    if (ack != 0x00)
//    {
//        return -1;
//    }         

//    HAL_Delay(50);
    
    return 0;
}

int MLX90641_I2CRead(uint8_t slaveAddr, uint16_t startAddress, uint16_t nMemAddressRead, uint16_t *data)
{
    uint8_t* bp = (uint8_t*) data;

    int ack = 0;
    int cnt = 0;

    ack = HAL_I2C_Mem_Read(&hi2c2, (slaveAddr<<1), startAddress, I2C_MEMADD_SIZE_16BIT, bp, nMemAddressRead*2, 500);

    if (ack != HAL_OK)
    {
        return -1;
    }
    
    for(cnt=0; cnt < nMemAddressRead*2; cnt+=2) {
    	uint8_t tmpbytelsb = bp[cnt+1];
    	bp[cnt+1] = bp[cnt];
    	bp[cnt] = tmpbytelsb;
    }

    return 0;
} 

void MLX90641_I2CFreqSet(int freq)
{
	
}

int MLX90641_I2CWrite(uint8_t slaveAddr, uint16_t writeAddress, uint16_t data)
{
    uint8_t sa;
    int ack = 0;
    uint8_t cmd[2];
    static uint16_t dataCheck;
    

    sa = (slaveAddr << 1);
    cmd[0] = data >> 8;
    cmd[1] = data & 0x00FF;

    HAL_Delay(5);  
    //ack = i2c.write(sa, cmd, 4, 0);
    ack = HAL_I2C_Mem_Write(&hi2c2, sa, writeAddress, I2C_MEMADD_SIZE_16BIT, cmd, sizeof(cmd), 500);
		
    if (ack != 0x00)
    {
        return -1;
    }
    
    MLX90641_I2CRead(slaveAddr,writeAddress,1, &dataCheck);
    
    if ( dataCheck != data)
    {
        return -2;
    }
    
    return 0;
}

