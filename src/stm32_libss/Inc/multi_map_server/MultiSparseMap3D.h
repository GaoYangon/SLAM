#ifndef _ROS_multi_map_server_MultiSparseMap3D_h
#define _ROS_multi_map_server_MultiSparseMap3D_h

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "ros/msg.h"
#include "multi_map_server/SparseMap3D.h"
#include "geometry_msgs/Pose.h"

namespace multi_map_server
{

  class MultiSparseMap3D : public ros::Msg
  {
    public:
      uint32_t maps_length;
      typedef multi_map_server::SparseMap3D _maps_type;
      _maps_type st_maps;
      _maps_type * maps;
      uint32_t origins_length;
      typedef geometry_msgs::Pose _origins_type;
      _origins_type st_origins;
      _origins_type * origins;

    MultiSparseMap3D():
      maps_length(0), st_maps(), maps(nullptr),
      origins_length(0), st_origins(), origins(nullptr)
    {
    }

    virtual int serialize(unsigned char *outbuffer) const override
    {
      int offset = 0;
      *(outbuffer + offset + 0) = (this->maps_length >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->maps_length >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->maps_length >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->maps_length >> (8 * 3)) & 0xFF;
      offset += sizeof(this->maps_length);
      for( uint32_t i = 0; i < maps_length; i++){
      offset += this->maps[i].serialize(outbuffer + offset);
      }
      *(outbuffer + offset + 0) = (this->origins_length >> (8 * 0)) & 0xFF;
      *(outbuffer + offset + 1) = (this->origins_length >> (8 * 1)) & 0xFF;
      *(outbuffer + offset + 2) = (this->origins_length >> (8 * 2)) & 0xFF;
      *(outbuffer + offset + 3) = (this->origins_length >> (8 * 3)) & 0xFF;
      offset += sizeof(this->origins_length);
      for( uint32_t i = 0; i < origins_length; i++){
      offset += this->origins[i].serialize(outbuffer + offset);
      }
      return offset;
    }

    virtual int deserialize(unsigned char *inbuffer) override
    {
      int offset = 0;
      uint32_t maps_lengthT = ((uint32_t) (*(inbuffer + offset))); 
      maps_lengthT |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1); 
      maps_lengthT |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2); 
      maps_lengthT |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3); 
      offset += sizeof(this->maps_length);
      if(maps_lengthT > maps_length)
        this->maps = (multi_map_server::SparseMap3D*)realloc(this->maps, maps_lengthT * sizeof(multi_map_server::SparseMap3D));
      maps_length = maps_lengthT;
      for( uint32_t i = 0; i < maps_length; i++){
      offset += this->st_maps.deserialize(inbuffer + offset);
        memcpy( &(this->maps[i]), &(this->st_maps), sizeof(multi_map_server::SparseMap3D));
      }
      uint32_t origins_lengthT = ((uint32_t) (*(inbuffer + offset))); 
      origins_lengthT |= ((uint32_t) (*(inbuffer + offset + 1))) << (8 * 1); 
      origins_lengthT |= ((uint32_t) (*(inbuffer + offset + 2))) << (8 * 2); 
      origins_lengthT |= ((uint32_t) (*(inbuffer + offset + 3))) << (8 * 3); 
      offset += sizeof(this->origins_length);
      if(origins_lengthT > origins_length)
        this->origins = (geometry_msgs::Pose*)realloc(this->origins, origins_lengthT * sizeof(geometry_msgs::Pose));
      origins_length = origins_lengthT;
      for( uint32_t i = 0; i < origins_length; i++){
      offset += this->st_origins.deserialize(inbuffer + offset);
        memcpy( &(this->origins[i]), &(this->st_origins), sizeof(geometry_msgs::Pose));
      }
     return offset;
    }

    virtual const char * getType() override { return "multi_map_server/MultiSparseMap3D"; };
    virtual const char * getMD5() override { return "2e3d76c98ee3e2b23a422f64965f6418"; };

  };

}
#endif
