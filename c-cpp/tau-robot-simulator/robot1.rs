Collide
{
  if %CollideRobot
    Scan()
  else
    TurnLeft(120)
    Block()
  endif
}
 
TargetDetected
{
  # we detected a target : fire at it
  # CannonTurnTo(#%TargetHeading)
  # Block()
  while %IsTargetRobot
    Shoot()
    Scan()
  endwhile
}

# Missile hit event handler
MH
{
   Forward(80)
}

Idle
{
  TurnLeft(7)
  RadarTurnTo(%RobotHeading)
  CannonTurnTo(% RobotHeading)
  $advance = random(10, 45)
  Forward($advance)                # move around
  Scan()                     # search for a target
}

#
# called upon init
#
PowerUp
{
  # set event handlers
  RadarTurnTo(%RobotHeading)
  CannonTurnTo(%RobotHeading)
  RegisterTargetDetect(TargetDetected, 5)
  RegisterIdle(Idle)
  RegisterMissile(MH,1)
  RegisterCollision(Collide,3)
}
