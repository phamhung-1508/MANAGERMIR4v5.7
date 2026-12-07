#ifndef PH_MASTER_SELECTION_H
#define PH_MASTER_SELECTION_H
#include <wchar.h>
#include <string.h>
#include "device_status.h"
#define PH_ID_NAME_LEN 64
/* Identity used for the view only; not a change to protocol or saved data. */
typedef struct { wchar_t name[PH_ID_NAME_LEN]; unsigned char device[16]; } MasterIdentity;
static inline int master_identity_index(const MasterIdentity *items,int count,const MasterIdentity *key){
 for(int i=0;i<count;i++)if(!memcmp(items[i].device,key->device,16)&&!wcscmp(items[i].name,key->name))return i;
 return -1;
}

static inline int master_identity_equal(const MasterIdentity *a,const MasterIdentity *b){
 return !memcmp(a->device,b->device,16)&&!wcscmp(a->name,b->name);
}
static inline int master_order_find(const MasterIdentity *items,int count,const MasterIdentity *key){
 for(int i=0;i<count;i++)if(master_identity_equal(&items[i],key))return i;
 return -1;
}
/* Move one identity to its final zero-based index. Returns 1 when changed. */
static inline int master_order_move(MasterIdentity *items,int count,int from,int to){
 if(!items||from<0||to<0||from>=count||to>=count||from==to)return 0;
 MasterIdentity moving=items[from];
 if(from<to)memmove(&items[from],&items[from+1],(size_t)(to-from)*sizeof(*items));
 else memmove(&items[to+1],&items[to],(size_t)(from-to)*sizeof(*items));
 items[to]=moving;return 1;
}
static inline int master_range_selected(int row,int a,int b,int additive,int previous){
 if(a>b){int t=a;a=b;b=t;}
 return (a>=0&&row>=a&&row<=b)||(additive&&previous);
}
static inline int master_can_dispatch(int used,int seen,uint64_t now,uint64_t last,uint64_t pending){
 return device_live(used,seen,now,last)&&!pending;
}
#endif
