<!-- One section per question a reviewer would otherwise have to ask. Keep the
     headings; drop a section only when it genuinely does not apply, and say why
     in Exclusions rather than deleting it silently. -->

## Problem

<!-- The gap, and what goes wrong if it stays. Name the consequence, not the
     file list: "a regression would leave main green on Windows". -->

## Approach

<!-- Bulleted by mechanism, not by file: what was chosen, and why not the
     obvious alternative. A reader should be able to disagree with a decision
     here without reading the diff. -->

## Verification

<!-- Evidence actually gathered, not intended. Name the negative cases you ran
     — the deliberate break, the bad input, the forced failure. If CI is the
     evidence, link the run: .../actions/runs/<id>. Never claim a green run
     without its id, and never claim one you have not read. -->

## Risk and rollback

<!-- Additive or invasive, which files it touches, and the exact revert. If it
     cannot be reverted cleanly, say so here rather than discovering it later. -->

## Exclusions

<!-- What a reviewer might reasonably expect in this PR and deliberately is not.
     Repeat the issue's non-goals that survived into the diff, and name the
     follow-up that carries them. -->

Closes #
