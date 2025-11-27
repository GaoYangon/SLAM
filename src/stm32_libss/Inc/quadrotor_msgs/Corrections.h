#ifndef _ROS_quadrotor_msgs_Corrections_h
#define _ROS_quadrotor_msgs_Corrections_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"

namespace quadrotor_msgs
{

  class Corrections : public ros::Msg
  {
    public:
      typedef double _kf_correction_type;
      _kf_correction_type kf_correction;
      double angle_corrections[2];

    Corrections():
      kf_correction(0),
      angle_corrections()
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      union {
        double real;
        uint64_t base;
      } u_kf_correction;
      u_kf_correction.real = this->kf_correction;
      *(outbuffer + offset + 0) = (u_kf_correction.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_kf_correction.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_kf_correction.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_kf_correction.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_kf_correction.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_kf_correction.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_kf_correction.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_kf_correction.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->kf_correction);
      for( uint32_t i = 0; i < 2; i++){
      union {
        double real;
        uint64_t base;
      } u_angle_correctionsi;
      u_angle_correctionsi.real = this->angle_corrections[i];
      *(outbuffer + offset + 0) = (u_angle_correctionsi.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_angle_correctionsi.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_angle_correctionsi.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_angle_correctionsi.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_angle_correctionsi.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_angle_correctionsi.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_angle_correctionsi.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_angle_correctionsi.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->angle_corrections[i]);
      }
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      union {
        double real;
        uint64_t base;
      } u_kf_correction;
      u_kf_correction.base = 0;
      u_kf_correction.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_kf_correction.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_kf_correction.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_kf_correction.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_kf_correction.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_kf_correction.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_kf_correction.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_kf_correction.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->kf_correction = u_kf_correction.real;
      offset += sizeof(this->kf_correction);
      for( uint32_t i = 0; i < 2; i++){
      union {
        double real;
        uint64_t base;
      } u_angle_correctionsi;
      u_angle_correctionsi.base = 0;
      u_angle_correctionsi.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_angle_correctionsi.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_angle_correctionsi.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_angle_correctionsi.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_angle_correctionsi.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_angle_correctionsi.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_angle_correctionsi.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_angle_correctionsi.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->angle_corrections[i] = u_angle_correctionsi.real;
      offset += sizeof(this->angle_corrections[i]);
      }
     return offset;
    }

    virtual const char * getType() override { return "quadrotor_msgs/Corrections"; };
    virtual const char * getMD5() override { return "61e86887a75fe520847d3256306360f5"; };

  };

}
#endif
