Collide
{
  if %CollideRobot  
    Shoot()
  else
    TurnLeft(120)
  endif
}
 
TargetDetected
{
  # we detected a target : fire at it
  CannonTurnTo(%TargetHeading)
  Block()
  Shoot()
}
#
# Missile hit event handler
#
MH
{
   Forward(50)
}

Idle
{
  TurnLeft(6)
  RadarTurnTo(%RobotHeading)
  CannonTurnTo(%RobotHeading)
  $advance = random(20,50)
  Forward($advance)                # move around
  Scan()                     # search for a target
}

#
# called upon init
#
PowerUp
{
  # set event handlers
  RegisterTargetDetect(TargetDetected, 5)
  RegisterIdle(Idle)
  RegisterMissile(MH,1)
  RegisterCollision(Collide,3)
}
