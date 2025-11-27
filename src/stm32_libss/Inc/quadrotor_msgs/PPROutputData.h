#ifndef _ROS_quadrotor_msgs_PPROutputData_h
#define _ROS_quadrotor_msgs_PPROutputData_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"
#include "std_msgs/Header.h"

namespace quadrotor_msgs
{

  class PPROutputData : public ros::Msg
  {
    public:
      typedef std_msgs::Header _header_type;
      _header_type header;
      typedef uint16_t _quad_time_type;
      _quad_time_type quad_time;
      typedef double _des_thrust_type;
      _des_thrust_type des_thrust;
      typedef double _des_roll_type;
      _des_roll_type des_roll;
      typedef double _des_pitch_type;
      _des_pitch_type des_pitch;
      typedef double _des_yaw_type;
      _des_yaw_type des_yaw;
      typedef double _est_roll_type;
      _est_roll_type est_roll;
      typedef double _est_pitch_type;
      _est_pitch_type est_pitch;
      typedef double _est_yaw_type;
      _est_yaw_type est_yaw;
      typedef double _est_angvel_x_type;
      _est_angvel_x_type est_angvel_x;
      typedef double _est_angvel_y_type;
      _est_angvel_y_type est_angvel_y;
      typedef double _est_angvel_z_type;
      _est_angvel_z_type est_angvel_z;
      typedef double _est_acc_x_type;
      _est_acc_x_type est_acc_x;
      typedef double _est_acc_y_type;
      _est_acc_y_type est_acc_y;
      typedef double _est_acc_z_type;
      _est_acc_z_type est_acc_z;
      uint16_t pwm[4];

    PPROutputData():
      header(),
      quad_time(0),
      des_thrust(0),
      des_roll(0),
      des_pitch(0),
      des_yaw(0),
      est_roll(0),
      est_pitch(0),
      est_yaw(0),
      est_angvel_x(0),
      est_angvel_y(0),
      est_angvel_z(0),
      est_acc_x(0),
      est_acc_y(0),
      est_acc_z(0),
      pwm()
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      offset += this->header.serialize(outbuffer + offset);
      *(outbuffer + offset + 0) = (this->quad_time >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->quad_time >> (8 * 1)) & 0xFF;
      offset += sizeof(this->quad_time);
      union {
        double real;
        uint64_t base;
      } u_des_thrust;
      u_des_thrust.real = this->des_thrust;
      *(outbuffer + offset + 0) = (u_des_thrust.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_des_thrust.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_des_thrust.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_des_thrust.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_des_thrust.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_des_thrust.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_des_thrust.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_des_thrust.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->des_thrust);
      union {
        double real;
        uint64_t base;
      } u_des_roll;
      u_des_roll.real = this->des_roll;
      *(outbuffer + offset + 0) = (u_des_roll.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_des_roll.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_des_roll.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_des_roll.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_des_roll.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_des_roll.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_des_roll.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_des_roll.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->des_roll);
      union {
        double real;
        uint64_t base;
      } u_des_pitch;
      u_des_pitch.real = this->des_pitch;
      *(outbuffer + offset + 0) = (u_des_pitch.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_des_pitch.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_des_pitch.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_des_pitch.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_des_pitch.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_des_pitch.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_des_pitch.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_des_pitch.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->des_pitch);
      union {
        double real;
        uint64_t base;
      } u_des_yaw;
      u_des_yaw.real = this->des_yaw;
      *(outbuffer + offset + 0) = (u_des_yaw.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_des_yaw.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_des_yaw.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_des_yaw.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_des_yaw.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_des_yaw.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_des_yaw.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_des_yaw.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->des_yaw);
      union {
        double real;
        uint64_t base;
      } u_est_roll;
      u_est_roll.real = this->est_roll;
      *(outbuffer + offset + 0) = (u_est_roll.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_roll.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_roll.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_roll.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_roll.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_roll.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_roll.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_roll.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_roll);
      union {
        double real;
        uint64_t base;
      } u_est_pitch;
      u_est_pitch.real = this->est_pitch;
      *(outbuffer + offset + 0) = (u_est_pitch.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_pitch.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_pitch.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_pitch.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_pitch.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_pitch.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_pitch.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_pitch.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_pitch);
      union {
        double real;
        uint64_t base;
      } u_est_yaw;
      u_est_yaw.real = this->est_yaw;
      *(outbuffer + offset + 0) = (u_est_yaw.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_yaw.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_yaw.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_yaw.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_yaw.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_yaw.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_yaw.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_yaw.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_yaw);
      union {
        double real;
        uint64_t base;
      } u_est_angvel_x;
      u_est_angvel_x.real = this->est_angvel_x;
      *(outbuffer + offset + 0) = (u_est_angvel_x.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_angvel_x.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_angvel_x.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_angvel_x.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_angvel_x.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_angvel_x.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_angvel_x.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_angvel_x.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_angvel_x);
      union {
        double real;
        uint64_t base;
      } u_est_angvel_y;
      u_est_angvel_y.real = this->est_angvel_y;
      *(outbuffer + offset + 0) = (u_est_angvel_y.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_angvel_y.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_angvel_y.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_angvel_y.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_angvel_y.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_angvel_y.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_angvel_y.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_angvel_y.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_angvel_y);
      union {
        double real;
        uint64_t base;
      } u_est_angvel_z;
      u_est_angvel_z.real = this->est_angvel_z;
      *(outbuffer + offset + 0) = (u_est_angvel_z.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_angvel_z.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_angvel_z.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_angvel_z.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_angvel_z.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_angvel_z.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_angvel_z.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_angvel_z.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_angvel_z);
      union {
        double real;
        uint64_t base;
      } u_est_acc_x;
      u_est_acc_x.real = this->est_acc_x;
      *(outbuffer + offset + 0) = (u_est_acc_x.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_acc_x.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_acc_x.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_acc_x.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_acc_x.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_acc_x.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_acc_x.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_acc_x.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_acc_x);
      union {
        double real;
        uint64_t base;
      } u_est_acc_y;
      u_est_acc_y.real = this->est_acc_y;
      *(outbuffer + offset + 0) = (u_est_acc_y.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_acc_y.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_acc_y.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_acc_y.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_acc_y.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_acc_y.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_acc_y.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_acc_y.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_acc_y);
      union {
        double real;
        uint64_t base;
      } u_est_acc_z;
      u_est_acc_z.real = this->est_acc_z;
      *(outbuffer + offset + 0) = (u_est_acc_z.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_est_acc_z.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_est_acc_z.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_est_acc_z.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_est_acc_z.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_est_acc_z.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_est_acc_z.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_est_acc_z.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->est_acc_z);
      for( uint32_t i = 0; i < 4; i++){
      *(outbuffer + offset + 0) = (this->pwm[i] >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->pwm[i] >> (8 * 1)) & 0xFF;
      offset += sizeof(this->pwm[i]);
      }
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      offset += this->header.deserialize(inbuffer + offset);
      this->quad_time =  ((uint16_t) (*(inbuffer + offset)));
      this->quad_time |= ((uint16_t) (*(inbuffer + offset + 1))) << (8 * 1);
      offset += sizeof(this->quad_time);
      union {
        double real;
        uint64_t base;
      } u_des_thrust;
      u_des_thrust.base = 0;
      u_des_thrust.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_des_thrust.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_des_thrust.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_des_thrust.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_des_thrust.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_des_thrust.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_des_thrust.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_des_thrust.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->des_thrust = u_des_thrust.real;
      offset += sizeof(this->des_thrust);
      union {
        double real;
        uint64_t base;
      } u_des_roll;
      u_des_roll.base = 0;
      u_des_roll.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_des_roll.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_des_roll.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_des_roll.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_des_roll.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_des_roll.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_des_roll.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_des_roll.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->des_roll = u_des_roll.real;
      offset += sizeof(this->des_roll);
      union {
        double real;
        uint64_t base;
      } u_des_pitch;
      u_des_pitch.base = 0;
      u_des_pitch.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_des_pitch.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_des_pitch.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_des_pitch.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_des_pitch.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_des_pitch.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_des_pitch.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_des_pitch.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->des_pitch = u_des_pitch.real;
      offset += sizeof(this->des_pitch);
      union {
        double real;
        uint64_t base;
      } u_des_yaw;
      u_des_yaw.base = 0;
      u_des_yaw.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_des_yaw.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_des_yaw.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_des_yaw.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_des_yaw.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_des_yaw.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_des_yaw.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_des_yaw.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->des_yaw = u_des_yaw.real;
      offset += sizeof(this->des_yaw);
      union {
        double real;
        uint64_t base;
      } u_est_roll;
      u_est_roll.base = 0;
      u_est_roll.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_roll.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_roll.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_roll.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_roll.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_roll.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_roll.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_roll.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_roll = u_est_roll.real;
      offset += sizeof(this->est_roll);
      union {
        double real;
        uint64_t base;
      } u_est_pitch;
      u_est_pitch.base = 0;
      u_est_pitch.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_pitch.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_pitch.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_pitch.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_pitch.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_pitch.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_pitch.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_pitch.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_pitch = u_est_pitch.real;
      offset += sizeof(this->est_pitch);
      union {
        double real;
        uint64_t base;
      } u_est_yaw;
      u_est_yaw.base = 0;
      u_est_yaw.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_yaw.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_yaw.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_yaw.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_yaw.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_yaw.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_yaw.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_yaw.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_yaw = u_est_yaw.real;
      offset += sizeof(this->est_yaw);
      union {
        double real;
        uint64_t base;
      } u_est_angvel_x;
      u_est_angvel_x.base = 0;
      u_est_angvel_x.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_angvel_x.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_angvel_x.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_angvel_x.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_angvel_x.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_angvel_x.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_angvel_x.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_angvel_x.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_angvel_x = u_est_angvel_x.real;
      offset += sizeof(this->est_angvel_x);
      union {
        double real;
        uint64_t base;
      } u_est_angvel_y;
      u_est_angvel_y.base = 0;
      u_est_angvel_y.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_angvel_y.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_angvel_y.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_angvel_y.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_angvel_y.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_angvel_y.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_angvel_y.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_angvel_y.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_angvel_y = u_est_angvel_y.real;
      offset += sizeof(this->est_angvel_y);
      union {
        double real;
        uint64_t base;
      } u_est_angvel_z;
      u_est_angvel_z.base = 0;
      u_est_angvel_z.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_angvel_z.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_angvel_z.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_angvel_z.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_angvel_z.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_angvel_z.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_angvel_z.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_angvel_z.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_angvel_z = u_est_angvel_z.real;
      offset += sizeof(this->est_angvel_z);
      union {
        double real;
        uint64_t base;
      } u_est_acc_x;
      u_est_acc_x.base = 0;
      u_est_acc_x.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_acc_x.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_acc_x.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_acc_x.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_acc_x.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_acc_x.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_acc_x.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_acc_x.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_acc_x = u_est_acc_x.real;
      offset += sizeof(this->est_acc_x);
      union {
        double real;
        uint64_t base;
      } u_est_acc_y;
      u_est_acc_y.base = 0;
      u_est_acc_y.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_acc_y.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_acc_y.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_acc_y.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_acc_y.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_acc_y.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_acc_y.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_acc_y.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_acc_y = u_est_acc_y.real;
      offset += sizeof(this->est_acc_y);
      union {
        double real;
        uint64_t base;
      } u_est_acc_z;
      u_est_acc_z.base = 0;
      u_est_acc_z.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_est_acc_z.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_est_acc_z.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_est_acc_z.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_est_acc_z.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_est_acc_z.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_est_acc_z.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_est_acc_z.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->est_acc_z = u_est_acc_z.real;
      offset += sizeof(this->est_acc_z);
      for( uint32_t i = 0; i < 4; i++){
      this->pwm[i] =  ((uint16_t) (*(inbuffer + offset)));
      this->pwm[i] |= ((uint16_t) (*(inbuffer + offset + 1))) << (8 * 1);
      offset += sizeof(this->pwm[i]);
      }
     return offset;
    }

    virtual const char * getType() override { return "quadrotor_msgs/PPROutputData"; };
    virtual const char * getMD5() override { return "732c0e3ca36f241464f8c445e78a0d0a"; };

  };

}
#endif
