#ifndef _ROS_quadrotor_msgs_LQRTrajectory_h
#define _ROS_quadrotor_msgs_LQRTrajectory_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"
#include "std_msgs/Header.h"

namespace quadrotor_msgs
{

  class LQRTrajectory : public ros::Msg
  {
    public:
      typedef std_msgs::Header _header_type;
      _header_type header;
      typedef uint32_t _trajectory_id_type;
      _trajectory_id_type trajectory_id;
      typedef uint32_t _action_type;
      _action_type action;
      typedef double _r_type;
      _r_type r;
      typedef double _start_yaw_type;
      _start_yaw_type start_yaw;
      typedef double _final_yaw_type;
      _final_yaw_type final_yaw;
      double s0[6];
      double ut[3];
      double sf[6];
      typedef double _t_f_type;
      _t_f_type t_f;
      typedef const char* _debug_info_type;
      _debug_info_type debug_info;
      enum { ACTION_ADD =    1 };
      enum { ACTION_ABORT =    2 };
      enum { ACTION_WARN_START =    3 };
      enum { ACTION_WARN_FINAL =    4 };
      enum { ACTION_WARN_IMPOSSIBLE =    5 };

    LQRTrajectory():
      header(),
      trajectory_id(0),
      action(0),
      r(0),
      start_yaw(0),
      final_yaw(0),
      s0(),
      ut(),
      sf(),
      t_f(0),
      debug_info("")
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      offset += this->header.serialize(outbuffer + offset);
      *(outbuffer + offset + 0) = (this->trajectory_id >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->trajectory_id >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->trajectory_id >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->trajectory_id >> (8 * 3)) & 0xFF;
      offset += sizeof(this->trajectory_id);
      *(outbuffer + offset + 0) = (this->action >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->action >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->action >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->action >> (8 * 3)) & 0xFF;
      offset += sizeof(this->action);
      union {
        double real;
        uint64_t base;
      } u_r;
      u_r.real = this->r;
      *(outbuffer + offset + 0) = (u_r.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_r.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_r.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_r.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_r.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_r.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_r.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_r.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->r);
      union {
        double real;
        uint64_t base;
      } u_start_yaw;
      u_start_yaw.real = this->start_yaw;
      *(outbuffer + offset + 0) = (u_start_yaw.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_start_yaw.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_start_yaw.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_start_yaw.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_start_yaw.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_start_yaw.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_start_yaw.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_start_yaw.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->start_yaw);
      union {
        double real;
        uint64_t base;
      } u_final_yaw;
      u_final_yaw.real = this->final_yaw;
      *(outbuffer + offset + 0) = (u_final_yaw.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_final_yaw.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_final_yaw.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_final_yaw.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_final_yaw.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_final_yaw.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_final_yaw.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_final_yaw.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->final_yaw);
      for( uint32_t i = 0; i < 6; i++){
      union {
        double real;
        uint64_t base;
      } u_s0i;
      u_s0i.real = this->s0[i];
      *(outbuffer + offset + 0) = (u_s0i.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_s0i.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_s0i.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_s0i.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_s0i.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_s0i.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_s0i.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_s0i.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->s0[i]);
      }
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_uti;
      u_uti.real = this->ut[i];
      *(outbuffer + offset + 0) = (u_uti.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_uti.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_uti.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_uti.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_uti.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_uti.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_uti.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_uti.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->ut[i]);
      }
      for( uint32_t i = 0; i < 6; i++){
      union {
        double real;
        uint64_t base;
      } u_sfi;
      u_sfi.real = this->sf[i];
      *(outbuffer + offset + 0) = (u_sfi.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_sfi.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_sfi.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_sfi.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_sfi.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_sfi.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_sfi.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_sfi.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->sf[i]);
      }
      union {
        double real;
        uint64_t base;
      } u_t_f;
      u_t_f.real = this->t_f;
      *(outbuffer + offset + 0) = (u_t_f.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_t_f.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_t_f.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_t_f.base >> (8 * 3)) & 0xFF;
      *(outbuffer + offset + 4) = (u_t_f.base >> (8 * 4)) & 0xFF;
      *(outbuffer + offset + 5) = (u_t_f.base >> (8 * 5)) & 0xFF;
      *(outbuffer + offset + 6) = (u_t_f.base >> (8 * 6)) & 0xFF;
      *(outbuffer + offset + 7) = (u_t_f.base >> (8 * 7)) & 0xFF;
      offset += sizeof(this->t_f);
      uint32_t length_debug_info = strlen(this->debug_info);
      varToArr(outbuffer + offset, length_debug_info);
      offset += 4;
      memcpy(outbuffer + offset, this->debug_info, length_debug_info);
      offset += length_debug_info;
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      offset += this->header.deserialize(inbuffer + offset);
      this->trajectory_id =  ((uint32_t) (*(inbuffer + offset)));
      this->trajectory_id |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      this->trajectory_id |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      this->trajectory_id |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      offset += sizeof(this->trajectory_id);
      this->action =  ((uint32_t) (*(inbuffer + offset)));
      this->action |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      this->action |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      this->action |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      offset += sizeof(this->action);
      union {
        double real;
        uint64_t base;
      } u_r;
      u_r.base = 0;
      u_r.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_r.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_r.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_r.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_r.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_r.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_r.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_r.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->r = u_r.real;
      offset += sizeof(this->r);
      union {
        double real;
        uint64_t base;
      } u_start_yaw;
      u_start_yaw.base = 0;
      u_start_yaw.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_start_yaw.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_start_yaw.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_start_yaw.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_start_yaw.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_start_yaw.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_start_yaw.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_start_yaw.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->start_yaw = u_start_yaw.real;
      offset += sizeof(this->start_yaw);
      union {
        double real;
        uint64_t base;
      } u_final_yaw;
      u_final_yaw.base = 0;
      u_final_yaw.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_final_yaw.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_final_yaw.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_final_yaw.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_final_yaw.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_final_yaw.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_final_yaw.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_final_yaw.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->final_yaw = u_final_yaw.real;
      offset += sizeof(this->final_yaw);
      for( uint32_t i = 0; i < 6; i++){
      union {
        double real;
        uint64_t base;
      } u_s0i;
      u_s0i.base = 0;
      u_s0i.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_s0i.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_s0i.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_s0i.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_s0i.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_s0i.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_s0i.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_s0i.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->s0[i] = u_s0i.real;
      offset += sizeof(this->s0[i]);
      }
      for( uint32_t i = 0; i < 3; i++){
      union {
        double real;
        uint64_t base;
      } u_uti;
      u_uti.base = 0;
      u_uti.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_uti.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_uti.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_uti.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_uti.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_uti.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_uti.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_uti.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->ut[i] = u_uti.real;
      offset += sizeof(this->ut[i]);
      }
      for( uint32_t i = 0; i < 6; i++){
      union {
        double real;
        uint64_t base;
      } u_sfi;
      u_sfi.base = 0;
      u_sfi.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_sfi.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_sfi.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_sfi.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_sfi.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_sfi.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_sfi.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_sfi.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->sf[i] = u_sfi.real;
      offset += sizeof(this->sf[i]);
      }
      union {
        double real;
        uint64_t base;
      } u_t_f;
      u_t_f.base = 0;
      u_t_f.base |= ((uint64_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_t_f.base |= ((uint64_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_t_f.base |= ((uint64_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_t_f.base |= ((uint64_t) (*(inbuffer + offset + 3))) << (8 * 3);
      u_t_f.base |= ((uint64_t) (*(inbuffer + offset + 4))) << (8 * 4);
      u_t_f.base |= ((uint64_t) (*(inbuffer + offset + 5))) << (8 * 5);
      u_t_f.base |= ((uint64_t) (*(inbuffer + offset + 6))) << (8 * 6);
      u_t_f.base |= ((uint64_t) (*(inbuffer + offset + 7))) << (8 * 7);
      this->t_f = u_t_f.real;
      offset += sizeof(this->t_f);
      uint32_t length_debug_info;
      arrToVar(length_debug_info, (inbuffer + offset));
      offset += 4;
      for(unsigned int k= offset; k< offset+length_debug_info; ++k){
          inbuffer[k-1]=inbuffer[k];
      }
      inbuffer[offset+length_debug_info-1]=0;
      this->debug_info = (char *)(inbuffer + offset-1);
      offset += length_debug_info;
     return offset;
    }

    virtual const char * getType() override { return "quadrotor_msgs/LQRTrajectory"; };
    virtual const char * getMD5() override { return "46be446c56bc8bf131978edfc4464480"; };

  };

}
#endif
