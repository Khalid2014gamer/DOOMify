# DOOMIFY — build it in the cloud

This folder contains the DOOMIFY JUCE source project plus a GitHub Actions workflow
that builds a Windows VST3 automatically.

## What you do

1. Sign in at https://github.com/ (create a free account if needed).
2. Click the **+** button near the top-right, then **New repository**.
3. Name it `DOOMIFY`, choose **Public** or **Private**, then create it.
4. On the new repository page, choose **Add file → Upload files**.
5. Open this extracted folder on your computer and upload **all its contents**.
   Important: upload the `.github` folder too. It contains the automatic build recipe.
6. Click **Commit changes**.
7. Open the repository's **Actions** tab.
8. Select **Build DOOMIFY VST3 (Windows)** in the left sidebar.
9. Click **Run workflow**, then the green **Run workflow** button.
10. Wait for the run to finish with a green check mark.
11. Open the completed run and find **Artifacts** near the bottom.
12. Download `DOOMIFY-Windows-VST3.zip` and extract it.
13. Copy `DOOMIFY.vst3` into:
    `C:\Program Files\Common Files\VST3\`
14. In FL Studio, open **Options → Manage plugins → Find plugins**.

## Notes

- GitHub Actions compiles the plugin on a hosted Windows machine.
- The first build downloads JUCE from its official Git repository.
- This is still a source-code prototype; it is not a finished commercial-grade guitar
  amp simulator. It applies distortion, filtering, noise and glitch effects to incoming audio.
- Do not share repository secrets or passwords. No secrets are needed for this build.
