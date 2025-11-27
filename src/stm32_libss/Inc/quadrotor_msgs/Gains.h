#ifndef _ROS_quadrotor_msgs_Gains_h
#define _ROS_quadrotor_msgs_Gains_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"

namespace quadrotor_msgs
{

  class Gains : public ros::Msg
  {
    public:
      typedef double _Kp_type;
      _Kp_type Kp;
      typedef double _Kd_type;
      _Kd_type Kd;
      typedef double _Kp_yaw_type;
      _Kp_yaw_type Kp_yaw;
      typedef double _Kd_yaw_type;
      _Kd_yaw_type Kd_yaw;

    Gains():
      Kp(0),
      Kd(0),
      Kp_yaw(0),
      Kd_yaw(0)
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      union {
        double real;
        uint64_t base;
      } u_Kp;
      u_Kp.real = this->Kp;
      *(outbuffer + offset + 0) = (u_Kp.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_Kp.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_Kp.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_Kp.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_Kp.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_Kp.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_Kp.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_Kp.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->Kp);
      union {
        double real;
        uint64_t base;
      } u_Kd;
      u_Kd.real = this->Kd;
      *(outbuffer + offset + 0) = (u_Kd.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_Kd.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_Kd.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_Kd.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_Kd.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_Kd.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_Kd.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_Kd.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->Kd);
      union {
        double real;
        uint64_t base;
      } u_Kp_yaw;
      u_Kp_yaw.real = this->Kp_yaw;
      *(outbuffer + offset + 0) = (u_Kp_yaw.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_Kp_yaw.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_Kp_yaw.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_Kp_yaw.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_Kp_yaw.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_Kp_yaw.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_Kp_yaw.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_Kp_yaw.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->Kp_yaw);
      union {
        double real;
        uint64_t base;
      } u_Kd_yaw;
      u_Kd_yaw.real = this->Kd_yaw;
      *(outbuffer + offset + 0) = (u_Kd_yaw.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_Kd_yaw.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_Kd_yaw.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_Kd_yaw.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_Kd_yaw.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_Kd_yaw.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_Kd_yaw.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_Kd_yaw.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->Kd_yaw);
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      union {
        double real;
        uint64_t base;
      } u_Kp;
      u_Kp.base = 0;
      u_Kp.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_Kp.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_Kp.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_Kp.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_Kp.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_Kp.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_Kp.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_Kp.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->Kp = u_Kp.real;
      offset += sizeof(this->Kp);
      union {
        double real;
        uint64_t base;
      } u_Kd;
      u_Kd.base = 0;
      u_Kd.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_Kd.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_Kd.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_Kd.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_Kd.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_Kd.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_Kd.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_Kd.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->Kd = u_Kd.real;
      offset += sizeof(this->Kd);
      union {
        double real;
        uint64_t base;
      } u_Kp_yaw;
      u_Kp_yaw.base = 0;
      u_Kp_yaw.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_Kp_yaw.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_Kp_yaw.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_Kp_yaw.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_Kp_yaw.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_Kp_yaw.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_Kp_yaw.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_Kp_yaw.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->Kp_yaw = u_Kp_yaw.real;
      offset += sizeof(this->Kp_yaw);
      union {
        double real;
        uint64_t base;
      } u_Kd_yaw;
      u_Kd_yaw.base = 0;
      u_Kd_yaw.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_Kd_yaw.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_Kd_yaw.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_Kd_yaw.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_Kd_yaw.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_Kd_yaw.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_Kd_yaw.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_Kd_yaw.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->Kd_yaw = u_Kd_yaw.real;
      offset += sizeof(this->Kd_yaw);
     return offset;
    }

    virtual const char * getType() override { return "quadrotor_msgs/Gains"; };
    virtual const char * getMD5() override { return "b82763b9f24e5595e2a816aa779c9461"; };

  };

}
#endif
