#include "RL_QP_ForceTask.h"
#include "../ForceRLController.h"

void RL_QP_ForceTask::configure(const mc_rtc::Configuration & config)
{
}

void RL_QP_ForceTask::start(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.utils_.start_rl_state(ctl, "RL_QP_ForceTask");
  ctl.initializeState(false, FORCE_TASK, true);
  ctl.wrenchTask_LFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.wrenchTask_RFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.FDTask->refAccel(ctl.refJointAccel);
  ctl.FDTask->weight(1.0);
  ctl.solver().addTask(ctl.FDTask);
  ctl.solver().addTask(ctl.wrenchTask_LFoot);
  ctl.solver().addTask(ctl.wrenchTask_RFoot);
  mc_rtc::log::info("RL_QP_ForceTask state started");
}

bool RL_QP_ForceTask::run(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController&>(ctl_);
  ctl.utils_.run_rl_state(ctl, "RL_QP_ForceTask");
  ctl.tasksComputation(ctl.q_rl);
  ctl.wrenchTask_LFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.wrenchTask_RFoot->targetTorque(ctl.wrenchTorqueTarget);
  ctl.FDTask->refAccel(ctl.refJointAccel);
  return false;
}

void RL_QP_ForceTask::teardown(mc_control::fsm::Controller & ctl_)
{
  auto & ctl = static_cast<ForceRLController &>(ctl_);
  ctl.solver().removeTask(ctl.wrenchTask_LFoot);
  ctl.solver().removeTask(ctl.wrenchTask_RFoot);
  ctl.utils_.teardown_rl_state(ctl, "RL_QP_ForceTask");
}

EXPORT_SINGLE_STATE("RL_QP_ForceTask", RL_QP_ForceTask)
