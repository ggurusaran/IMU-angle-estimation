/*
 * mpu6050.c
 *
 *  Created on: May 28, 2026
 *      Author: gurus
 */
#include <mpu6050.h>
#include <stdint.h>
#include <stdio.h>
#include <main.h>

MPU6050_t MPU6050;
extern I2C_HandleTypeDef hi2c1;

//SENSOR SPECIFIC READ WRITE OPERATION FOR MPU6050

HAL_StatusTypeDef  MPU6050_Writebyte(uint8_t reg_addr, uint8_t val)
{
	return HAL_I2C_Mem_Write(&hi2c1, (MPU6050_ADDR<<1), reg_addr, I2C_MEMADD_SIZE_8BIT, &val, 1, 100);
}

HAL_StatusTypeDef  MPU6050_Writebytes(uint8_t reg_addr, uint8_t len, uint8_t* data)
{
	return HAL_I2C_Mem_Write(&hi2c1, (MPU6050_ADDR<<1), reg_addr, I2C_MEMADD_SIZE_8BIT, data, len, 100);

}

HAL_StatusTypeDef  MPU6050_Readbyte(uint8_t reg_addr, uint8_t* data)
{
	return HAL_I2C_Mem_Read(&hi2c1, (MPU6050_ADDR<<1), reg_addr, I2C_MEMADD_SIZE_8BIT, data, 1, 100);
}

HAL_StatusTypeDef  MPU6050_Readbytes(uint8_t reg_addr, uint8_t len, uint8_t* data)
{
	return HAL_I2C_Mem_Read(&hi2c1, (MPU6050_ADDR<<1), reg_addr, I2C_MEMADD_SIZE_8BIT, data, len, 100);
}

void mpu6050_init()
{
	//configuring gyro angle and DLPF
	HAL_StatusTypeDef ret = HAL_I2C_IsDeviceReady(&hi2c1, (MPU6050_ADDR<<1), 1, 100);
	if (ret == HAL_OK){
		printf("device is Ready!!\r\n");
	}else{
		printf("Device not ready!! check connection!!\r\n");
	}

	//POWER MGMT Reg to control sleep mode - IMU sensor in low power sleep mode by default, reset BIT6 to exit from sleep mode
	uint8_t temp_data = 0x00;
	ret = MPU6050_Writebyte(REG_PWR_MGMT_1, temp_data);
	if (ret == HAL_OK)
	{
		printf("Exiting from SLEEP_MODE....DONE!\r\n");
	}else{
		printf("Failed to exit SLEEP_MODE\r\n");
	}

	//configuring gyro params
	 temp_data = FS_GYRO_500;
	ret = MPU6050_Writebyte(REG_CONFIG_GYRO, temp_data);
	if (ret == HAL_OK)
	{
		printf("writing to register GYRO_CONFIG....DONE!\r\n");
	}else{
		printf("Failed writing to GYRO_CONFIG\r\n");
	}

	//configuration acceleration param
    temp_data = FS_ACC_4G;
	ret = MPU6050_Writebyte(REG_CONFIG_ACC, temp_data);
	if (ret == HAL_OK)
	{
		printf("writing to register ACC_CONFIG....DONE!\r\n");
	}else{
		printf("Failed writing to ACC_CONFIG\r\n");
	}
}

void MPU6050_Read_All(MPU6050_t *mpu6050)
{
    uint8_t data[14];

    MPU6050_Readbytes(REG_DATA_ACC, 14, data);

    /* Raw Accelerometer */
    mpu6050->acc_x_raw = (int16_t)((data[0] << 8) | data[1]);
    mpu6050->acc_y_raw = (int16_t)((data[2] << 8) | data[3]);
    mpu6050->acc_z_raw = (int16_t)((data[4] << 8) | data[5]);

    /* Raw Temperature */
    mpu6050->temperature_raw = (int16_t)((data[6] << 8) | data[7]);

    /* Raw Gyroscope */
    mpu6050->gyro_x_raw = (int16_t)((data[8] << 8) | data[9]);
    mpu6050->gyro_y_raw = (int16_t)((data[10] << 8) | data[11]);
    mpu6050->gyro_z_raw = (int16_t)((data[12] << 8) | data[13]);

    /* Convert Accelerometer Raw -> g */
    mpu6050->acc_x = (float)mpu6050->acc_x_raw / 8192.0f;
    mpu6050->acc_y = (float)mpu6050->acc_y_raw / 8192.0f;
    mpu6050->acc_z = (float)mpu6050->acc_z_raw / 8192.0f;

    /* Convert Temperature */
    mpu6050->temperature = ((float)mpu6050->temperature_raw / 340.0f) + 36.53f;

    /* Convert Gyroscope Raw -> degree/sec */
    mpu6050->gyro_x = (float)mpu6050->gyro_x_raw / 65.5f;
    mpu6050->gyro_y = (float)mpu6050->gyro_y_raw / 65.5f;
    mpu6050->gyro_z = (float)mpu6050->gyro_z_raw / 65.5f;

    //printf("Acc_x:%.2f,Acc_y:%.2f,Acc_z:%.2f  Gyro_x:%.2f,Gyro_y:%.2f,Gyro_z:%.2f\r\n",mpu6050->acc_x, mpu6050->acc_y, mpu6050->acc_z,
    //		mpu6050->gyro_x, mpu6050->gyro_y, mpu6050->gyro_z);
}
