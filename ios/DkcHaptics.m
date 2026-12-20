#import <UIKit/UIKit.h>
/* Strong DkcHaptic for Apple platforms; src/dkc_features.c provides a weak
 * no-op elsewhere. strength 1 = button press (light), 2 = heavy (reserved). */
void DkcHaptic(int strength) {
  static UIImpactFeedbackGenerator *light, *heavy;
  dispatch_async(dispatch_get_main_queue(), ^{
    if (!light) {
      light = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
      heavy = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleHeavy];
      [light prepare]; [heavy prepare];
    }
    if (strength >= 2) [heavy impactOccurred]; else [light impactOccurred];
  });
}
