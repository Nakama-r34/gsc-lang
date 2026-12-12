#ifndef LIST_H
#define LIST_H

//////////////////////////////////////////////////
// Linked List Queue

#define check_nil(nil,p)  ((p) == 0 || (p) == nil)
#define set_nil(nil,p)    ((p) = nil)

#define sll_queue_push_generic(nil,first,last,new,next) ( \
  check_nil(nil,first) ? (                                \
    (first)=(last)=(new),                                 \
    set_nil(nil,(new)->next)                              \
  ): (                                                    \
    (last)->next=(new),(last)=(new),                      \
    set_nil(nil,(new)->next)                              \
  )                                                       \
)

#define sll_queue_push_front_generic(nil,first,last,new,next) ( \
  check_nil(nil,first) ? (                                      \
    (first)=(last)=(new),                                       \
    set_nil(nil,(new)->next)                                    \
  ): (                                                          \
    (new)->next=(first),                                        \
    (first)=(new)                                               \
  )                                                             \
)

#define sll_queue_pop_genric(nil,first,last,next) ( \
  (first)==(last) ? (                               \
    set_nil(nil,first),                             \
    set_nil(nil,last)                               \
  ): (                                              \
    (first)=(first)->next                           \
  )                                                 \
)

#define sll_for_each_generic(nil,head,item,next) \
  for((item) = (head); !check_nil(nil,item); (item) = (item)->next)

#define sll_queue_push(first,last,new) \
  sll_queue_push_generic(NULL,first,last,new,next)

#define sll_queue_push_front(first,last,new) \
  sll_queue_push_front_generic(NULL,first,last,new,next)

#define sll_queue_pop(first,last) \
  sll_queue_pop_generic(NULL,first,last,next)

#define sll_for_each(head,item) \
  sll_for_each_generic(NULL,head,item,next)

#endif // LIST_H
