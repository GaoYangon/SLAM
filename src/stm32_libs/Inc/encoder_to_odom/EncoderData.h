#ifndef _ROS_encoder_to_odom_EncoderData_h
#define _ROS_encoder_to_odom_EncoderData_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"
#include "std_msgs/Header.h"

namespace encoder_to_odom
{

  class EncoderData : public ros::Msg
  {
    public:
      typedef std_msgs::Header _header_type;
      _header_type header;
      typedef int32_t _fl_encoder_type;
      _fl_encoder_type fl_encoder;
      typedef int32_t _fr_encoder_type;
      _fr_encoder_type fr_encoder;
      typedef int32_t _rl_encoder_type;
      _rl_encoder_type rl_encoder;
      typedef int32_t _rr_encoder_type;
      _rr_encoder_type rr_encoder;
      typedef float _fl_velocity_type;
      _fl_velocity_type fl_velocity;
      typedef float _fr_velocity_type;
      _fr_velocity_type fr_velocity;
      typedef float _rl_velocity_type;
      _rl_velocity_type rl_velocity;
      typedef float _rr_velocity_type;
      _rr_velocity_type rr_velocity;

    EncoderData():
      header(),
      fl_encoder(0),
      fr_encoder(0),
      rl_encoder(0),
      rr_encoder(0),
      fl_velocity(0),
      fr_velocity(0),
      rl_velocity(0),
      rr_velocity(0)
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      offset += this->header.serialize(outbuffer + offset);
      union {
        int32_t real;
        uint32_t base;
      } u_fl_encoder;
      u_fl_encoder.real = this->fl_encoder;
      *(outbuffer + offset + 0) = (u_fl_encoder.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_fl_encoder.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_fl_encoder.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_fl_encoder.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->fl_encoder);
      union {
        int32_t real;
        uint32_t base;
      } u_fr_encoder;
      u_fr_encoder.real = this->fr_encoder;
      *(outbuffer + offset + 0) = (u_fr_encoder.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_fr_encoder.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_fr_encoder.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_fr_encoder.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->fr_encoder);
      union {
        int32_t real;
        uint32_t base;
      } u_rl_encoder;
      u_rl_encoder.real = this->rl_encoder;
      *(outbuffer + offset + 0) = (u_rl_encoder.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_rl_encoder.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_rl_encoder.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_rl_encoder.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->rl_encoder);
      union {
        int32_t real;
        uint32_t base;
      } u_rr_encoder;
      u_rr_encoder.real = this->rr_encoder;
      *(outbuffer + offset + 0) = (u_rr_encoder.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_rr_encoder.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_rr_encoder.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_rr_encoder.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->rr_encoder);
      union {
        float real;
        uint32_t base;
      } u_fl_velocity;
      u_fl_velocity.real = this->fl_velocity;
      *(outbuffer + offset + 0) = (u_fl_velocity.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_fl_velocity.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_fl_velocity.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_fl_velocity.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->fl_velocity);
      union {
        float real;
        uint32_t base;
      } u_fr_velocity;
      u_fr_velocity.real = this->fr_velocity;
      *(outbuffer + offset + 0) = (u_fr_velocity.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_fr_velocity.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_fr_velocity.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_fr_velocity.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->fr_velocity);
      union {
        float real;
        uint32_t base;
      } u_rl_velocity;
      u_rl_velocity.real = this->rl_velocity;
      *(outbuffer + offset + 0) = (u_rl_velocity.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_rl_velocity.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_rl_velocity.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_rl_velocity.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->rl_velocity);
      union {
        float real;
        uint32_t base;
      } u_rr_velocity;
      u_rr_velocity.real = this->rr_velocity;
      *(outbuffer + offset + 0) = (u_rr_velocity.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_rr_velocity.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_rr_velocity.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_rr_velocity.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->rr_velocity);
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      offset += this->header.deserialize(inbuffer + offset);
      union {
        int32_t real;
        uint32_t base;
      } u_fl_encoder;
      u_fl_encoder.base = 0;
      u_fl_encoder.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_fl_encoder.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_fl_encoder.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_fl_encoder.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->fl_encoder = u_fl_encoder.real;
      offset += sizeof(this->fl_encoder);
      union {
        int32_t real;
        uint32_t base;
      } u_fr_encoder;
      u_fr_encoder.base = 0;
      u_fr_encoder.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_fr_encoder.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_fr_encoder.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_fr_encoder.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->fr_encoder = u_fr_encoder.real;
      offset += sizeof(this->fr_encoder);
      union {
        int32_t real;
        uint32_t base;
      } u_rl_encoder;
      u_rl_encoder.base = 0;
      u_rl_encoder.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_rl_encoder.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_rl_encoder.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_rl_encoder.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->rl_encoder = u_rl_encoder.real;
      offset += sizeof(this->rl_encoder);
      union {
        int32_t real;
        uint32_t base;
      } u_rr_encoder;
      u_rr_encoder.base = 0;
      u_rr_encoder.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_rr_encoder.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_rr_encoder.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_rr_encoder.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->rr_encoder = u_rr_encoder.real;
      offset += sizeof(this->rr_encoder);
      union {
        float real;
        uint32_t base;
      } u_fl_velocity;
      u_fl_velocity.base = 0;
      u_fl_velocity.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_fl_velocity.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_fl_velocity.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_fl_velocity.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->fl_velocity = u_fl_velocity.real;
      offset += sizeof(this->fl_velocity);
      union {
        float real;
        uint32_t base;
      } u_fr_velocity;
      u_fr_velocity.base = 0;
      u_fr_velocity.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_fr_velocity.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_fr_velocity.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_fr_velocity.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->fr_velocity = u_fr_velocity.real;
      offset += sizeof(this->fr_velocity);
      union {
        float real;
        uint32_t base;
      } u_rl_velocity;
      u_rl_velocity.base = 0;
      u_rl_velocity.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_rl_velocity.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_rl_velocity.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_rl_velocity.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->rl_velocity = u_rl_velocity.real;
      offset += sizeof(this->rl_velocity);
      union {
        float real;
        uint32_t base;
      } u_rr_velocity;
      u_rr_velocity.base = 0;
      u_rr_velocity.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_rr_velocity.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_rr_velocity.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_rr_velocity.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->rr_velocity = u_rr_velocity.real;
      offset += sizeof(this->rr_velocity);
     return offset;
    }

    virtual const char * getType() override { return "encoder_to_odom/EncoderData"; };
    virtual const char * getMD5() override { return "c061e59c21d70c29a038059ed3cbb379"; };

  };

}
#endif
