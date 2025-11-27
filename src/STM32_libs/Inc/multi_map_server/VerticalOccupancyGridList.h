#ifndef _ROS_multi_map_server_VerticalOccupancyGridList_h
#define _ROS_multi_map_server_VerticalOccupancyGridList_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"

namespace multi_map_server
{

  class VerticalOccupancyGridList : public ros::Msg
  {
    public:
      typedef float _x_type;
      _x_type x;
      typedef float _y_type;
      _y_type y;
      uint32_t upper_length;
      typedef int32_t _upper_type;
      _upper_type st_upper;
      _upper_type * upper;
      uint32_t lower_length;
      typedef int32_t _lower_type;
      _lower_type st_lower;
      _lower_type * lower;
      uint32_t mass_length;
      typedef int32_t _mass_type;
      _mass_type st_mass;
      _mass_type * mass;

    VerticalOccupancyGridList():
      x(0),
      y(0),
      upper_length(0), st_upper(), upper(nullptr),
      lower_length(0), st_lower(), lower(nullptr),
      mass_length(0), st_mass(), mass(nullptr)
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      union {
        float real;
        uint32_t base;
      } u_x;
      u_x.real = this->x;
      *(outbuffer + offset + 0) = (u_x.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_x.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_x.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_x.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->x);
      union {
        float real;
        uint32_t base;
      } u_y;
      u_y.real = this->y;
      *(outbuffer + offset + 0) = (u_y.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_y.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_y.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_y.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->y);
      *(outbuffer + offset + 0) = (this->upper_length >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->upper_length >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->upper_length >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->upper_length >> (8 * 3)) & 0xFF;
      offset += sizeof(this->upper_length);
      for( uint32_t i = 0; i < upper_length; i++){
      union {
        int32_t real;
        uint32_t base;
      } u_upperi;
      u_upperi.real = this->upper[i];
      *(outbuffer + offset + 0) = (u_upperi.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_upperi.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_upperi.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_upperi.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->upper[i]);
      }
      *(outbuffer + offset + 0) = (this->lower_length >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->lower_length >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->lower_length >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->lower_length >> (8 * 3)) & 0xFF;
      offset += sizeof(this->lower_length);
      for( uint32_t i = 0; i < lower_length; i++){
      union {
        int32_t real;
        uint32_t base;
      } u_loweri;
      u_loweri.real = this->lower[i];
      *(outbuffer + offset + 0) = (u_loweri.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_loweri.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_loweri.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_loweri.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->lower[i]);
      }
      *(outbuffer + offset + 0) = (this->mass_length >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->mass_length >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->mass_length >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->mass_length >> (8 * 3)) & 0xFF;
      offset += sizeof(this->mass_length);
      for( uint32_t i = 0; i < mass_length; i++){
      union {
        int32_t real;
        uint32_t base;
      } u_massi;
      u_massi.real = this->mass[i];
      *(outbuffer + offset + 0) = (u_massi.base >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (u_massi.base >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (u_massi.base >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (u_massi.base >> (8 * 3)) & 0xFF;
      offset += sizeof(this->mass[i]);
      }
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      union {
        float real;
        uint32_t base;
      } u_x;
      u_x.base = 0;
      u_x.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_x.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_x.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_x.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->x = u_x.real;
      offset += sizeof(this->x);
      union {
        float real;
        uint32_t base;
      } u_y;
      u_y.base = 0;
      u_y.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_y.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_y.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_y.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->y = u_y.real;
      offset += sizeof(this->y);
      uint32_t upper_lengthT = ((uint32_t) (*(inbuffer + offset))); 
      upper_lengthT |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1); 
      upper_lengthT |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2); 
      upper_lengthT |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3); 
      offset += sizeof(this->upper_length);
      if(upper_lengthT > upper_length)
        this->upper = (int32_t*)realloc(this->upper, upper_lengthT * sizeof(int32_t));
      upper_length = upper_lengthT;
      for( uint32_t i = 0; i < upper_length; i++){
      union {
        int32_t real;
        uint32_t base;
      } u_st_upper;
      u_st_upper.base = 0;
      u_st_upper.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_st_upper.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_st_upper.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_st_upper.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->st_upper = u_st_upper.real;
      offset += sizeof(this->st_upper);
        memcpy( &(this->upper[i]), &(this->st_upper), sizeof(int32_t));
      }
      uint32_t lower_lengthT = ((uint32_t) (*(inbuffer + offset))); 
      lower_lengthT |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1); 
      lower_lengthT |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2); 
      lower_lengthT |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3); 
      offset += sizeof(this->lower_length);
      if(lower_lengthT > lower_length)
        this->lower = (int32_t*)realloc(this->lower, lower_lengthT * sizeof(int32_t));
      lower_length = lower_lengthT;
      for( uint32_t i = 0; i < lower_length; i++){
      union {
        int32_t real;
        uint32_t base;
      } u_st_lower;
      u_st_lower.base = 0;
      u_st_lower.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_st_lower.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_st_lower.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_st_lower.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->st_lower = u_st_lower.real;
      offset += sizeof(this->st_lower);
        memcpy( &(this->lower[i]), &(this->st_lower), sizeof(int32_t));
      }
      uint32_t mass_lengthT = ((uint32_t) (*(inbuffer + offset))); 
      mass_lengthT |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1); 
      mass_lengthT |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2); 
      mass_lengthT |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3); 
      offset += sizeof(this->mass_length);
      if(mass_lengthT > mass_length)
        this->mass = (int32_t*)realloc(this->mass, mass_lengthT * sizeof(int32_t));
      mass_length = mass_lengthT;
      for( uint32_t i = 0; i < mass_length; i++){
      union {
        int32_t real;
        uint32_t base;
      } u_st_mass;
      u_st_mass.base = 0;
      u_st_mass.base |= ((uint32_t) (*(inbuffer + offset + 0))) << (8 * 0);
      u_st_mass.base |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1);
      u_st_mass.base |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2);
      u_st_mass.base |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3);
      this->st_mass = u_st_mass.real;
      offset += sizeof(this->st_mass);
        memcpy( &(this->mass[i]), &(this->st_mass), sizeof(int32_t));
      }
     return offset;
    }

    virtual const char * getType() override { return "multi_map_server/VerticalOccupancyGridList"; };
    virtual const char * getMD5() override { return "7ef85cc95b82747f51eb01a16bd7c795"; };

  };

}
#endif
