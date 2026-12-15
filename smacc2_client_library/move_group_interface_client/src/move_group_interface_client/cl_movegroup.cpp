// Copyright 2021 RobosoftAI Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

/*****************************************************************************************************************
 *
 * 	 Authors: Pablo Inigo Blasco, Brett Aldrich
 *
 ******************************************************************************************************************/

// tf2 renamed its headers to .hpp and dropped the .h shims after Kilted.
#if __has_include(<tf2/impl/utils.hpp>)
#include <tf2/impl/utils.hpp>
#else
#include <tf2/impl/utils.h>
#endif
// tf2 renamed its headers to .hpp and dropped the .h shims after Kilted.
#if __has_include(<tf2/utils.hpp>)
#include <tf2/utils.hpp>
#else
#include <tf2/utils.h>
#endif
#include <move_group_interface_client/cl_movegroup.hpp>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

using namespace std::chrono_literals;
using namespace moveit::planning_interface;

namespace cl_move_group_interface
{
namespace
{
// MoveGroupInterface::Options spells its namespace field without a trailing
// underscore from moveit2 2.9 onwards (it was move_group_namespace_ before).
// Pick whichever one the installed moveit actually declares, so this file
// builds against both. The int/long parameter only orders the overloads.
template <typename Options>
auto moveGroupNamespaceOf(const Options & o, int) -> decltype(o.move_group_namespace_)
{
  return o.move_group_namespace_;
}

template <typename Options>
auto moveGroupNamespaceOf(const Options & o, long) -> decltype(o.move_group_namespace)
{
  return o.move_group_namespace;
}
}  // namespace

ClMoveGroup::ClMoveGroup(const moveit::planning_interface::MoveGroupInterface::Options & options)
: options_(options)
{
}

ClMoveGroup::ClMoveGroup(std::string groupName) : options_(groupName) {}

ClMoveGroup::~ClMoveGroup() {}

void ClMoveGroup::onInitialize()
{
  moveGroupClientInterface = std::make_shared<MoveGroupInterface>(getNode(), options_);
  planningSceneInterface = std::make_shared<PlanningSceneInterface>(moveGroupNamespaceOf(options_, 0));
}

void ClMoveGroup::postEventMotionExecutionSucceded()
{
  RCLCPP_INFO(getLogger(), "[ClMoveGroup] Post Motion Success Event");
  postEventMotionExecutionSucceded_();
}

void ClMoveGroup::postEventMotionExecutionFailed()
{
  RCLCPP_INFO(getLogger(), "[ClMoveGroup] Post Motion Failure Event");
  postEventMotionExecutionFailed_();
}

const moveit::planning_interface::MoveGroupInterface::Options & ClMoveGroup::getOptions() const
{
  return options_;
}

}  // namespace cl_move_group_interface
