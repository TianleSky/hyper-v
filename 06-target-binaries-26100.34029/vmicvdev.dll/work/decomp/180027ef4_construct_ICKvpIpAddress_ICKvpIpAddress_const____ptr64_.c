
/* public: static void __cdecl std::_Default_allocator_traits<class std::allocator<struct
   ICKvpIpAddress> >::construct<struct ICKvpIpAddress,struct ICKvpIpAddress const & __ptr64>(class
   std::allocator<struct ICKvpIpAddress> & __ptr64,struct ICKvpIpAddress * __ptr64 const,struct
   ICKvpIpAddress const & __ptr64) */

void __cdecl
std::_Default_allocator_traits<std::allocator<ICKvpIpAddress>_>::
construct<ICKvpIpAddress,ICKvpIpAddress_const&___ptr64>
          (allocator<ICKvpIpAddress> *param_1,ICKvpIpAddress *param_2,ICKvpIpAddress *param_3)

{
  undefined8 uVar1;
  
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              *)param_2,
             (basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
              *)param_3);
  uVar1 = *(undefined8 *)(param_3 + 0x28);
  *(undefined8 *)(param_2 + 0x20) = *(undefined8 *)(param_3 + 0x20);
  *(undefined8 *)(param_2 + 0x28) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 0x38);
  *(undefined8 *)(param_2 + 0x30) = *(undefined8 *)(param_3 + 0x30);
  *(undefined8 *)(param_2 + 0x38) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 0x48);
  *(undefined8 *)(param_2 + 0x40) = *(undefined8 *)(param_3 + 0x40);
  *(undefined8 *)(param_2 + 0x48) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 0x58);
  *(undefined8 *)(param_2 + 0x50) = *(undefined8 *)(param_3 + 0x50);
  *(undefined8 *)(param_2 + 0x58) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 0x68);
  *(undefined8 *)(param_2 + 0x60) = *(undefined8 *)(param_3 + 0x60);
  *(undefined8 *)(param_2 + 0x68) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 0x78);
  *(undefined8 *)(param_2 + 0x70) = *(undefined8 *)(param_3 + 0x70);
  *(undefined8 *)(param_2 + 0x78) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 0x88);
  *(undefined8 *)(param_2 + 0x80) = *(undefined8 *)(param_3 + 0x80);
  *(undefined8 *)(param_2 + 0x88) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 0x98);
  *(undefined8 *)(param_2 + 0x90) = *(undefined8 *)(param_3 + 0x90);
  *(undefined8 *)(param_2 + 0x98) = uVar1;
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>::
  basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
            ((basic_string<unsigned_short,std::char_traits<unsigned_short>,std::allocator<unsigned_short>_>
              *)(param_2 + 0xa0),
             (basic_string<unsigned_short,struct_std::char_traits<unsigned_short>,class_std::allocator<unsigned_short>_>
              *)(param_3 + 0xa0));
  return;
}

