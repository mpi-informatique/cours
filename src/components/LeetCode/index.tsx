import React, { createContext, useContext, useState } from "react";
import CodeBlock from "@theme/CodeBlock";
import clsx from "clsx";

import styles from "./styles.module.css";

const FolderContext = createContext("");

type LeetCodeProps = {
  slug: string;
  title?: string;
  description?: string;
  indication: string;
  solution: string;
  children?: React.ReactNode;
};

export function LeetCodeTable({
  folder = "",
  children,
}: {
  folder?: string;
  children: React.ReactNode;
}): JSX.Element {
  return (
    <FolderContext.Provider value={folder}>
      <div className={styles.wrapper}>
        <table className={styles.table}>
          <thead>
            <tr>
              <th className={styles.colProblem}>Problème</th>
              <th className={styles.colDesc}>Description</th>
              <th className={styles.colActions}></th>
            </tr>
          </thead>
          <tbody>{children}</tbody>
        </table>
      </div>
    </FolderContext.Provider>
  );
}

export function LeetCode({
  slug,
  title,
  description,
  indication,
  solution,
  children,
}: LeetCodeProps): JSX.Element {
  const [showIndication, setShowIndication] = useState(false);
  const [showSolution, setShowSolution] = useState(false);

  const label =
    title ??
    slug
      .split("-")
      .map((mot) => mot.charAt(0).toUpperCase() + mot.slice(1))
      .join(" ");

  const folder = useContext(FolderContext);
  const file = `${slug.replace(/-/g, "_")}.c`;
  const relPath = folder ? `${folder}/${file}` : file;
  const skeletonUrl = `https://github.com/mpi-informatique/tp-environnement/blob/main/leetcode/${relPath}`;

  return (
    <>
      <tr>
        <td className={styles.colProblem}>
          <a
            href={`https://leetcode.com/problems/${slug}/`}
            target="_blank"
            rel="noopener noreferrer"
          >
            {label}
          </a>
        </td>
        <td className={styles.colDesc}>{description}</td>
        <td className={styles.colActions}>
          <div className={styles.actions}>
            <a
              href={skeletonUrl}
              target="_blank"
              rel="noopener noreferrer"
              className={styles.btn}
              title={`Ouvrir leetcode/${relPath} dans tp-environnement`}
            >
              Squelette
            </a>
            <button
              type="button"
              className={clsx(styles.btn, showIndication && styles.btnActive)}
              onClick={() => setShowIndication((v) => !v)}
              aria-expanded={showIndication}
            >
              Indication
            </button>
            <button
              type="button"
              className={clsx(
                styles.btn,
                styles.btnSolution,
                showSolution && styles.btnSolutionActive,
              )}
              onClick={() => setShowSolution((v) => !v)}
              aria-expanded={showSolution}
            >
              Solution
            </button>
          </div>
        </td>
      </tr>
      {showIndication && (
        <tr className={styles.detailRow}>
          <td colSpan={3} className={styles.indicationCell}>
            <strong>Indication :</strong> {indication}
          </td>
        </tr>
      )}
      {showSolution && (
        <tr className={styles.detailRow}>
          <td colSpan={3} className={styles.solutionCell}>
            {children && <div className={styles.recurrence}>{children}</div>}
            <CodeBlock language="c">{solution}</CodeBlock>
          </td>
        </tr>
      )}
    </>
  );
}
