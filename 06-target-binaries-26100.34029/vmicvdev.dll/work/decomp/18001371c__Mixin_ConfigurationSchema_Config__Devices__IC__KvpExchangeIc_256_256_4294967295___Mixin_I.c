
/* public: __cdecl ServiceDependencies<struct ISecurityManager,struct IVmbusServices,struct
   IVmManagementAccess,struct IVmMemoryManagement,struct IVmPartitionServices>::Mixin<class
   ConfigurationSchema<struct Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<class
   ICVdevDeviceBase> >::~Mixin<class ConfigurationSchema<struct
   Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<class ICVdevDeviceBase> >(void)
   __ptr64 */

void __thiscall
ServiceDependencies<ISecurityManager,IVmbusServices,IVmManagementAccess,IVmMemoryManagement,IVmPartitionServices>
::
Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
::
~Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
          (Mixin<ConfigurationSchema<Config::Devices::IC::KvpExchangeIc,256,256,4294967295>::Mixin<ICVdevDeviceBase>_>
           *this)

{
  _Tree_val<std::_Tree_simple_types<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>_>_>
  *this_00;
  
  _eh_vector_destructor_iterator_
            (this + 200,8,5,Microsoft::WRL::ComPtr<IUnknown>::~ComPtr<IUnknown>);
  this_00 = (_Tree_val<std::_Tree_simple_types<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>_>_>
             *)(this + 0xb8);
  std::
  _Tree_val<std::_Tree_simple_types<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>_>_>
  ::
  _Erase_tree<std::allocator<std::_Tree_node<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>,void*___ptr64>_>_>
            (this_00,(allocator<std::_Tree_node<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>,void*___ptr64>_>
                      *)this_00,
             *(_Tree_node<std::pair<unsigned_char_const_,Schema::VirtualMachines::Resources::GuestNetworkAdapterSetting>,void*___ptr64>
               **)(*(longlong *)this_00 + 8));
  operator_delete__(*(void **)this_00);
  std::vector<Config::Devices::IC::KvpEntry,std::allocator<Config::Devices::IC::KvpEntry>_>::_Tidy
            ((vector<Config::Devices::IC::KvpEntry,std::allocator<Config::Devices::IC::KvpEntry>_> *
             )(this + 0xa0));
  ICVdevDeviceBase::~ICVdevDeviceBase((ICVdevDeviceBase *)this);
  return;
}

