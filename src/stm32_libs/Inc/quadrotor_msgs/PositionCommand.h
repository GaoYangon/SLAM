#ifndef _ROS_quadrotor_msgs_PositionCommand_h
#define _ROS_quadrotor_msgs_PositionCommand_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"
#include "std_msgs/Header.h"
#include "geometry_msgs/Point.h"
#include "geometry_msgs/Vector3.h"

namespace quadrotor_msgs
{

  class PositionCommand : public ros::Msg
  {
    public:
      typedef std_msgs::Header _header_type;
      _header_type header;
      typedef geometry_msgs::Point _position_type;
      _position_type position;
      typedef geometry_msgs::Vector3 _velocity_type;
      _velocity_type velocity;
      typedef geometry_msgs::Vector3 _acceleration_type;
      _acceleration_type acceleration;
      typedef double _yaw_type;
      _yaw_type yaw;
      typedef double _yaw_dot_type;
      _yaw_dot_type yaw_dot;
      double kx[3];
      double kv[3];
      typedef uint32_t _trajectory_id_type;
      _trajectory_id_type trajectory_id;
      typedef uint8_t _trajectory_flag_type;
      _trajectory_flag_type trajectory_flag;
      enum { TRAJECTORY_STATUS_EMPTY =  0 };
      enum { TRAJECTORY_STATUS_READY =  1 };
      enum { TRAJECTORY_STATUS_COMPLETED =  3 };
      enum { TRAJECTROY_STATUS_ABORT =  4 };
      enum { TRAJECTORY_STATUS_ILLEGAL_START =  5 };
      enum { TRAJECTORY_STATUS_ILLEGAL_FINAL =  6 };
      enum { TRAJECTORY_STATUS_IMPOSSIBLE =  7 };

    PositionCommand():
      header(),
      position(),
      velocity(),
      acceleration(),
      yaw(0),
      yaw_dot(0),
      kx(),
      kv(),
      trajectory_id(0),
      trajectory_flag(0)
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      offset += this->header.serialize(outbuffer + offset);
      offset += this->position.serialize(outbuffer + offset);
      offset += this->velocity.serialize(outbuffer + offset);
      offset += this->acceleration.serialize(outbuffer + offset);
      union {
        double real;
        uint64_t base;
      } u_yaw;
      u_yaw.real = this->yaw;
      *(outbuffer + offset + 0) = (u_yaw.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_yaw.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_yaw.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_yaw.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_yaw.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_yaw.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_yaw.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_yaw.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->yaw);
      union {
        double real;
        uint64_t base;
      } u_yaw_dot;
      u_yaw_dot.real = this->yaw_dot;
      *(outbuffer + offset + 0) = (u_yaw_dot.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_yaw_dot.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_yaw_dot.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_yaw_dot.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_yaw_dot.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_yaw_dot.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_yaw_dot.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_yaw_dot.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->yaw_dot);
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_kxi;
      u_kxi.real = this->kx[i];
      *(outbuffer + offset + 0) = (u_kxi.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_kxi.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_kxi.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_kxi.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_kxi.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_kxi.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_kxi.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_kxi.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->kx[i]);
      }
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_kvi;
      u_kvi.real = this->kv[i];
      *(outbuffer + offset + 0) = (u_kvi.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_kvi.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_kvi.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_kvi.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_kvi.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_kvi.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_kvi.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_kvi.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->kv[i]);
      }
      *(outbuffer + offset + 0) = (this->trajectory_id >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->trajectory_id >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->trajectory_id >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->trajectory_id >> (8 * 3)) & 0xFF;
      offset += sizeof(this->trajectory_id);
      *(outbuffer + offset + 0) = (this->trajectory_flag >> (8 * 0)) & 0xFF;
      offset += sizeof(this->trajectory_flag);
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      offset += this->header.deserialize(inbuffer + offset);
      offset += this->position.deserialize(inbuffer + offset);
      offset += this->velocity.deserialize(inbuffer + offset);
      offset += this->acceleration.deserialize(inbuffer + offset);
      union {
        double real;
        uint64_t base;
      } u_yaw;
      u_yaw.base = 0;
      u_yaw.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_yaw.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_yaw.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_yaw.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_yaw.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_yaw.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_yaw.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_yaw.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->yaw = u_yaw.real;
      offset += sizeof(this->yaw);
      union {
        double real;
        uint64_t base;
      } u_yaw_dot;
      u_yaw_dot.base = 0;
      u_yaw_dot.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_yaw_dot.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_yaw_dot.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_yaw_dot.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_yaw_dot.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_yaw_dot.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_yaw_dot.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_yaw_dot.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->yaw_dot = u_yaw_dot.real;
      offset += sizeof(this->yaw_dot);
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_kxi;
      u_kxi.base = 0;
      u_kxi.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_kxi.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_kxi.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_kxi.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_kxi.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_kxi.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_kxi.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_kxi.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->kx[i] = u_kxi.real;
      offset += sizeof(this->kx[i]);
      }
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_kvi;
      u_kvi.base = 0;
      u_kvi.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_kvi.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_kvi.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_kvi.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_kvi.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_kvi.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_kvi.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_kvi.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->kv[i] = u_kvi.real;
      offset += sizeof(this->kv[i]);
      }
      this->trajectory_id =  ((uint32_t) (*(inbuffer + offset)));
      this->trajectory_id |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      this->trajectory_id |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      this->trajectory_id |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      offset += sizeof(this->trajectory_id);
      this->trajectory_flag =  ((uint8_t) (*(inbuffer + offset)));
      offset += sizeof(this->trajectory_flag);
     return offset;
    }

    virtual const char * getType() override { return "quadrotor_msgs/PositionCommand"; };
    virtual const char * getMD5() override { return "4712f0609ca29a79af79a35ca3e3967a"; };

  };

}
#endif
