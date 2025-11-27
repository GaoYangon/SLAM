#ifndef _ROS_multi_map_server_SparseMap3D_h
#define _ROS_multi_map_server_SparseMap3D_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"
#include "std_msgs/Header.h"
#include "nav_msgs/MapMetaData.h"
#include "multi_map_server/VerticalOccupancyGridList.h"

namespace multi_map_server
{

  class SparseMap3D : public ros::Msg
  {
    public:
      typedef std_msgs::Header _header_type;
      _header_type header;
      typedef nav_msgs::MapMetaData _info_type;
      _info_type info;
      uint32_t lists_length;
      typedef multi_map_server::VerticalOccupancyGridList _lists_type;
      _lists_type st_lists;
      _lists_type * lists;

    SparseMap3D():
      header(),
      info(),
      lists_length(0), st_lists(), lists(nullptr)
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      offset += this->header.serialize(outbuffer + offset);
      offset += this->info.serialize(outbuffer + offset);
      *(outbuffer + offset + 0) = (this->lists_length >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->lists_length >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->lists_length >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->lists_length >> (8 * 3)) & 0xFF;
      offset += sizeof(this->lists_length);
      for( uint32_t i = 0; i < lists_length; i++){
      offset += this->lists[i].serialize(outbuffer + offset);
      }
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      offset += this->header.deserialize(inbuffer + offset);
      offset += this->info.deserialize(inbuffer + offset);
      uint32_t lists_lengthT = ((uint32_t) (*(inbuffer + offset))); 
      lists_lengthT |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1); 
      lists_lengthT |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2); 
      lists_lengthT |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3); 
      offset += sizeof(this->lists_length);
      if(lists_lengthT > lists_length)
        this->lists = (multi_map_server::VerticalOccupancyGridList*)realloc(this->lists, lists_lengthT * sizeof(multi_map_server::VerticalOccupancyGridList));
      lists_length = lists_lengthT;
      for( uint32_t i = 0; i < lists_length; i++){
      offset += this->st_lists.deserialize(inbuffer + offset);
        memcpy( &(this->lists[i]), &(this->st_lists), sizeof(multi_map_server::VerticalOccupancyGridList));
      }
     return offset;
    }

    virtual const char * getType() override { return "multi_map_server/SparseMap3D"; };
    virtual const char * getMD5() override { return "a20102f0b3a02e95070dab4140b78fb5"; };

  };

}
#endif
