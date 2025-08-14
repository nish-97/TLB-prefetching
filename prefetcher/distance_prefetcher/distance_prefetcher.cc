#include <iostream>
#include <array>
#include <map>

// #include "cache.h"
#include "ptw.h"
#include "block.h"
#include "cache.h"

struct lookahead_entry
{
  int64_t address1 = INT64_MIN;
  int64_t address2 = INT64_MIN;
  // int degree = 0; // degree remaining
  // int dir =0;
};

struct predicted_distance_entry
{
  int64_t distance1 = INT64_MIN;
  int64_t distance2 = INT64_MIN;

  // predicted_distance_entry(int64_t d1,int64_t d2):distance1(d1),distance2(d2){}
};

int64_t curr_addr = 0;
int64_t prev_addr = INT64_MIN;
int64_t curr_distance = INT64_MIN;
int64_t prev_distance1 = 0;
int64_t prev_distance2 = 0;

// struct index_distance_entry{
// int64_t distance_entry;
// };

std::map<int64_t, predicted_distance_entry> prefetch_table;
std::map<CACHE *, lookahead_entry> lookahead;

void CACHE::pref_pprefetcherDdistance_prefetcher_initialize() { std::cout << NAME << "Distance Prefetcher" << std::endl; }

uint32_t CACHE::pref_pprefetcherDdistance_prefetcher_cache_operate(uint64_t addr, uint64_t ip, uint8_t cache_hit, uint8_t type, uint32_t metadata_in)
{
  // cout << "entered in cache_operate"<< endl;
  if (!cache_hit)
  {
    // cout << "inside tlb miss" << endl;
    curr_addr = addr >> LOG2_PAGE_SIZE;
    // cout << curr_addr << endl;
    curr_distance = curr_addr - prev_addr;
    if (prefetch_table.count(curr_distance) > 0 && (prefetch_table[curr_distance].distance1 != 0 && prefetch_table[curr_distance].distance2 != 0))
    {
      // cout<<"inside if condition at cache operate" << endl;
      // prefetch at d1 and d2
      //  prefetch_line(curr_addr+prefetch_table[curr_distance].distance1,true,metadata_in);
      //  prefetch_line(curr_addr+prefetch_table[curr_distance].distance2,true,metadata_in);

      /*-----------------------------------*/
      // PACKET *packet1=new PACKET();
      // PACKET *packet2=new PACKET();
      // packet1->v_address=curr_addr+prefetch_table[curr_distance].distance1;
      // packet2->v_address=curr_addr+prefetch_table[curr_distance].distance1+prefetch_table[curr_distance].distance2;
      /*----------------------------------*/

      // add_rq(packet1);
      // add_rq(packet2);

      lookahead[this] = {curr_addr + prefetch_table[curr_distance].distance1,
                         curr_addr + prefetch_table[curr_distance].distance1 + prefetch_table[curr_distance].distance2};
      cout<< "this is debug message for lookahead" << lookahead[this].address1 << lookahead[this].address2 << endl;    
    }
    else if (prefetch_table.count(curr_distance) > 0)
    {
      // do nothing
      // cout<<"inside elseif condition at cache operate" << endl;
    }
    else
    {
      // cout<<"inside else condition at cache operate" << endl;
      predicted_distance_entry pde;
      pde.distance1 = 0;
      pde.distance2 = 0;
      prefetch_table[curr_distance] = pde;
      cout<<prefetch_table[curr_distance].distance1<<endl;
    }
    //---------------------------------------------------------------------
    if(prev_distance1!=0)
    {
    if (prefetch_table[prev_distance1].distance1 == 0)
      prefetch_table[prev_distance1].distance1 = curr_distance;
    else if (prefetch_table[prev_distance1].distance2 == 0)
      prefetch_table[prev_distance1].distance2 = curr_distance;
    else
      prefetch_table[prev_distance1].distance1 = curr_distance;
    }
    //---------------------------------------------------------------------
     if(prev_distance2!=0)
    {
    if (prefetch_table[prev_distance2].distance1 == 0)
      prefetch_table[prev_distance2].distance1 = curr_distance;
    else if (prefetch_table[prev_distance2].distance2 == 0)
      prefetch_table[prev_distance2].distance2 = curr_distance;
    else
      prefetch_table[prev_distance2].distance1 = curr_distance;
    }
    //------------------------------------------------------------------------

    // update last two recent distances
    prev_distance1 = prev_distance2;
    prev_distance2 = curr_distance;
  }
  else
  {
  }

    prev_addr = curr_addr;

    if (auto [va1, va2] = lookahead[this]; va1 != 0 /*&& va2 > 0*/)
    {
    // cout<<"inside lookahead true"<<endl;    
    auto pf_addr1 = va1;
    auto pf_addr2 = va2;
    // cout<<va1<<endl;
    // cout<<va2<<endl;
    pf_addr1 = pf_addr1 << LOG2_PAGE_SIZE;
    // cl_addr=cl_addr<<LOG2_BLOCK_SIZE;
    if (virtual_prefetch || (pf_addr1 >0))
    {
      cout<<pf_addr1<<endl;
      bool success = prefetch_line(0, 0, pf_addr1, (get_occupancy(0, pf_addr1) < get_size(0, pf_addr1) / 2), 0);

      if (success)
      {
      cout<<"success prefetcher"<<endl;
        // logg.logCachePrefetchEvent(current_cycle, NAME, (pf_addr >> LOG2_BLOCK_SIZE));
        lookahead[this] = {};
      }
      // If we fail, try again next cycle
    }
    else
    {
      // cout<<"inside else operate"<<endl;
      // cout<<va1<<endl;
      // cout<<va2<<endl;  
      lookahead[this] = {};
    }
  }
    return metadata_in;
}

uint32_t CACHE::pref_pprefetcherDdistance_prefetcher_cache_fill(uint64_t addr, uint32_t set, uint32_t way, uint8_t prefetch, uint64_t evicted_addr, uint32_t metadata_in)
{
  return metadata_in;
}

void CACHE::pref_pprefetcherDdistance_prefetcher_cycle_operate()
{
  // cout << "cycle operate" << endl;

  // if (auto [va1, va2] = lookahead[this]; va1 != 0 /*&& va2 > 0*/)
  // {
  //   // cout<<"inside lookahead true"<<endl;    
  //   auto pf_addr1 = va1;
  //   auto pf_addr2 = va2;
  //   // cout<<va1<<endl;
  //   // cout<<va2<<endl;
  //   pf_addr1 = pf_addr1 << LOG2_PAGE_SIZE;
  //   // cl_addr=cl_addr<<LOG2_BLOCK_SIZE;
  //   if (virtual_prefetch /*|| (pf_addr >> LOG2_PAGE_SIZE) == (cl_addr >> LOG2_PAGE_SIZE)*/)
  //   {
  //     // cout<<"inside cycle operate"<<endl;
  //     bool success = prefetch_line(0, 0, pf_addr1, (get_occupancy(0, pf_addr1) < get_size(0, pf_addr1) / 2), 0);

  //     if (success)
  //     {
  //     // cout<<"success prefetcher"<<endl;
  //       // logg.logCachePrefetchEvent(current_cycle, NAME, (pf_addr >> LOG2_BLOCK_SIZE));
  //       lookahead[this] = {};
  //     }
  //     // If we fail, try again next cycle
  //   }
  //   else
  //   {
  //     // cout<<"inside else operate"<<endl;
  //     // cout<<va1<<endl;
  //     // cout<<va2<<endl;  
  //     lookahead[this] = {};
  //   }
  // }
}


void CACHE::pref_pprefetcherDdistance_prefetcher_final_stats()
{
  // cout << "entered in final stats" << endl;
  for(auto it = prefetch_table.cbegin(); it != prefetch_table.cend(); ++it)
{
    std::cout << it->first << " " << it->second.distance1 <<" " <<it->second.distance2 << endl;
}
}
