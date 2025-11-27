#ifndef _ROS_quadrotor_msgs_SO3Command_h
#define _ROS_quadrotor_msgs_SO3Command_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"
#include "std_msgs/Header.h"
#include "geometry_msgs/Vector3.h"
#include "geometry_msgs/Quaternion.h"
#include "quadrotor_msgs/AuxCommand.h"

namespace quadrotor_msgs
{

  class SO3Command : public ros::Msg
  {
    public:
      typedef std_msgs::Header _header_type;
      _header_type header;
      typedef geometry_msgs::Vector3 _force_type;
      _force_type force;
      typedef geometry_msgs::Quaternion _orientation_type;
      _orientation_type orientation;
      double kR[3];
      double kOm[3];
      typedef quadrotor_msgs::AuxCommand _aux_type;
      _aux_type aux;

    SO3Command():
      header(),
      force(),
      orientation(),
      kR(),
      kOm(),
      aux()
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      offset += this->header.serialize(outbuffer + offset);
      offset += this->force.serialize(outbuffer + offset);
      offset += this->orientation.serialize(outbuffer + offset);
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_kRi;
      u_kRi.real = this->kR[i];
      *(outbuffer + offset + 0) = (u_kRi.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_kRi.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_kRi.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_kRi.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_kRi.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_kRi.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_kRi.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_kRi.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->kR[i]);
      }
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_kOmi;
      u_kOmi.real = this->kOm[i];
      *(outbuffer + offset + 0) = (u_kOmi.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_kOmi.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_kOmi.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_kOmi.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_kOmi.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_kOmi.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_kOmi.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_kOmi.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->kOm[i]);
      }
      offset += this->aux.serialize(outbuffer + offset);
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      offset += this->header.deserialize(inbuffer + offset);
      offset += this->force.deserialize(inbuffer + offset);
      offset += this->orientation.deserialize(inbuffer + offset);
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_kRi;
      u_kRi.base = 0;
      u_kRi.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_kRi.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_kRi.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_kRi.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_kRi.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_kRi.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_kRi.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_kRi.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->kR[i] = u_kRi.real;
      offset += sizeof(this->kR[i]);
      }
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_kOmi;
      u_kOmi.base = 0;
      u_kOmi.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_kOmi.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_kOmi.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_kOmi.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_kOmi.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_kOmi.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_kOmi.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_kOmi.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->kOm[i] = u_kOmi.real;
      offset += sizeof(this->kOm[i]);
      }
      offset += this->aux.deserialize(inbuffer + offset);
     return offset;
    }

    virtual const char * getType() override { return "quadrotor_msgs/SO3Command"; };
    virtual const char * getMD5() override { return "a466650b2633e768513aa3bf62383c86"; };

  };

}
#endif
